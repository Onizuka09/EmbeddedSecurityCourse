"""
ecc_tool.py - P-256 helper for the STM32 PKA ECC / ECDSA lab.

Commands
  header   fetch the P-256 curve parameters (via openssl, built-in fallback) and
           write them to a C header using the same names as the firmware
  pubkey   derive Qx/Qy from a private scalar d (to compare with the board output)
  verify   verify an ECDSA(SHA-256) signature produced by the STM32

Examples
  python ecc_tool.py header --out ecc_p256.h

  # Paste the board output directly (CMOX format: pub = X||Y, sig = R||S)
  python ecc_tool.py verify --text "Hello World!" --pub <128 hex> --sig <128 hex>

  # Same, but with the private key instead of the public key
  python ecc_tool.py verify --text "Hello World!" --priv <64 hex> --sig <128 hex>
  
  # Separate values (PKA format) still work
  python ecc_tool.py verify --hash  --qx <64 hex> --qy <64 hex> --r <64 hex> --s <64 hex>

  # Pass the hash printed by the board instead of the message
  python ecc_tool.py verify --hash <64 hex> --pub ... --sig ...

  # Derive the public key from a private key
   python ecc_tool.py pubkey --priv <64 hex>

Formats accepted for --pub: 64 bytes X||Y, or 65 bytes 04||X||Y (uncompressed point).
Formats accepted for --sig: 64 bytes R||S.  Hex may contain 0x, spaces, commas, colons.
"""

import argparse
import hashlib
import re
import subprocess
import sys

from cryptography.exceptions import InvalidSignature
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ec, utils

# FIPS 186-4 / SEC2 secp256r1 (fallback if openssl is not available)
FALLBACK = {
    "p": "FFFFFFFF00000001000000000000000000000000FFFFFFFFFFFFFFFFFFFFFFFF",
    "a": "FFFFFFFF00000001000000000000000000000000FFFFFFFFFFFFFFFFFFFFFFFC",
    "b": "5AC635D8AA3A93E7B3EBBD55769886BC651D06B0CC53B0F63BCE3C3E27D2604B",
    "n": "FFFFFFFF00000000FFFFFFFFFFFFFFFFBCE6FAADA7179E84F3B9CAC2FC632551",
    "Gx": "6B17D1F2E12C4247F8BCE6E563A440F277037D812DEB33A0F4A13945D898C296",
    "Gy": "4FE342E2FE1A7F9B8EE7EB4A7C0F9E162BCE33576B315ECECBB6406837BF51F5",
}


def parse_hex(s: str, length=None) -> bytes:
    b = bytes.fromhex(re.sub(r"(0x|[\s,:])", "", s.strip(), flags=re.I))
    if length and len(b) != length:
        sys.exit(f"error: expected {length} bytes, got {len(b)}")
    return b


def curve_from_openssl():
    out = subprocess.run(["openssl", "ecparam", "-name", "prime256v1", "-param_enc", "explicit",
                          "-text", "-noout"], check=True, capture_output=True, text=True).stdout
    sections, cur = {}, None
    for line in out.splitlines():
        if line and not line[0].isspace():
            cur = line.split(":")[0].strip()
            sections[cur] = ""
        elif cur:
            sections[cur] += line.strip()

    def to32(x):
        return bytes.fromhex(x.replace(":", "")).rjust(32, b"\0")[-32:]

    gen = bytes.fromhex(sections["Generator (uncompressed)"].replace(":", ""))
    assert gen[0] == 4
    return {"p": to32(sections["Prime"]).hex().upper(), "a": to32(sections["A"]).hex().upper(),
            "b": to32(sections["B"]).hex().upper(), "n": to32(sections["Order"]).hex().upper(),
            "Gx": gen[1:33].hex().upper(), "Gy": gen[33:65].hex().upper()}


def c_array(name, hexstr, comment=""):
    data = bytes.fromhex(hexstr)
    rows = [", ".join("0x%02X" % b for b in data[i:i + 8]) + "," for i in range(0, len(data), 8)]
    c = f"  /* {comment} */\n" if comment else ""
    return f"{c}static const uint8_t {name}[{len(data)}] = {{\n\t" + "\n\t".join(rows) + "\n};\n"


def do_header(a):
    try:
        src, c = "openssl", curve_from_openssl()
    except Exception as e:  # openssl missing / unexpected format
        print(f"openssl unavailable ({e.__class__.__name__}), using built-in constants", file=sys.stderr)
        src, c = "built-in", dict(FALLBACK)
    p, aa = int(c["p"], 16), int(c["a"], 16)
    assert aa == p - 3, "unexpected curve: a != p-3"
    a_abs = "%064X" % 3  # PKA wants |a| plus a sign flag
    with open(a.out, "w") as f:
        f.write(f"/* P-256 (secp256r1 / prime256v1) domain parameters - source: {src} */\n")
        f.write("#ifndef ECC_P256_H\n#define ECC_P256_H\n\n#include <stdint.h>\n\n")
        f.write("#define EC_LEN 32\n#define EC_COEF_SIGN 1  /* 1 = a is negative (a = -3) */\n\n")
        f.write(c_array("P256_p", c["p"], "prime modulus"))
        f.write(c_array("P256_a_abs", a_abs, "|a| = 3, a = -3 mod p"))
        f.write(c_array("P256_b", c["b"], "curve coefficient b"))
        f.write(c_array("P256_n", c["n"], "group order"))
        f.write(c_array("P256_Gx", c["Gx"], "base point x"))
        f.write(c_array("P256_Gy", c["Gy"], "base point y"))
        f.write("\n#endif /* ECC_P256_H */\n")
    print(f"wrote {a.out} (curve data from {src})")


N_ORDER = int(FALLBACK["n"], 16)


def pub_from_d(d_bytes):
    d = int.from_bytes(d_bytes, "big")
    if not 1 <= d < N_ORDER:
        print("warning: private key is not in [1, n-1] - invalid for P-256!")
        sys.exit(1)
    return ec.derive_private_key(d, ec.SECP256R1()).public_key().public_numbers()


def parse_pub(s: str):
    """X||Y (64 bytes) or 04||X||Y (65 bytes) -> (x, y)"""
    b = parse_hex(s)
    if len(b) == 65 and b[0] == 4:
        b = b[1:]
    if len(b) != 64:
        sys.exit(f"error: public key must be 64 bytes (X||Y) or 65 bytes (04||X||Y), got {len(b)}")
    return int.from_bytes(b[:32], "big"), int.from_bytes(b[32:], "big")


def parse_sig(s: str):
    b = parse_hex(s)
    if len(b) != 64:
        sys.exit(f"error: signature must be 64 bytes (R||S), got {len(b)}")
    return int.from_bytes(b[:32], "big"), int.from_bytes(b[32:], "big")


def resolve_public(a):
    """Return (qx, qy) from --pub, --qx/--qy or --d/--priv; cross-check if several given."""
    candidates = {}
    if a.pub:
        candidates["--pub"] = parse_pub(a.pub)
    if a.qx or a.qy:
        if not (a.qx and a.qy):
            sys.exit("error: --qx and --qy must be given together")
        candidates["--qx/--qy"] = (int.from_bytes(parse_hex(a.qx, 32), "big"),
                                   int.from_bytes(parse_hex(a.qy, 32), "big"))
    if a.d:
        nums = pub_from_d(parse_hex(a.d, 32))
        candidates["--priv"] = (nums.x, nums.y)
    if not candidates:
        sys.exit("error: give a public key (--pub or --qx/--qy) or a private key (--priv)")
    first_name, first = next(iter(candidates.items()))
    for name, val in candidates.items():
        if val != first:
            print(f"MISMATCH: {name} does not match {first_name} - "
                  f"the private key and public key are NOT a pair")
            sys.exit(1)
    if len(candidates) > 1:
        print("Key check: private/public keys match (" + " = ".join(candidates) + ")")
    return first


def do_pubkey(a):
    nums = pub_from_d(parse_hex(a.d, 32))
    print("Qx :", "%064X" % nums.x)
    print("Qy :", "%064X" % nums.y)
    print("Pub:", "%064X%064X" % (nums.x, nums.y), "  (X||Y, CMOX format)")


def do_verify(a):
    if a.text is not None:
        digest = hashlib.sha256(a.text.encode()).digest()
    elif a.msg_hex:
        digest = hashlib.sha256(parse_hex(a.msg_hex)).digest()
    else:
        digest = parse_hex(a.hash, 32)
    if a.tamper:
        digest = bytes([digest[0] ^ 1]) + digest[1:]
    print("SHA-256 :", digest.hex().upper())

    qx, qy = resolve_public(a)

    if a.sig:
        r, s = parse_sig(a.sig)
    elif a.r and a.s:
        r = int.from_bytes(parse_hex(a.r, 32), "big")
        s = int.from_bytes(parse_hex(a.s, 32), "big")
    else:
        sys.exit("error: give --sig (R||S) or --r and --s")
    print("R       : %064X\nS       : %064X" % (r, s))
    if not (1 <= r < N_ORDER and 1 <= s < N_ORDER):
        print("Signature is NOT valid (r or s out of range [1, n-1])")
        sys.exit(1)

    try:
        pub = ec.EllipticCurvePublicNumbers(qx, qy, ec.SECP256R1()).public_key()
    except ValueError as e:
        sys.exit(f"Public key is NOT a valid P-256 point: {e}")
    try:
        pub.verify(utils.encode_dss_signature(r, s), digest, ec.ECDSA(utils.Prehashed(hashes.SHA256())))
        print("Signature is VALID")
    except InvalidSignature:
        print("Signature is NOT valid")
        sys.exit(1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    h = sub.add_parser("header")
    h.add_argument("--out", default="ecc_p256.h")
    h.set_defaults(fn=do_header)

    p = sub.add_parser("pubkey", help="derive the public key from a private key")
    p.add_argument("--priv", "--d", dest="d", required=True, help="private key, 32 bytes hex")
    p.set_defaults(fn=do_pubkey)

    v = sub.add_parser("verify", help="verify an ECDSA P-256 / SHA-256 signature")
    g = v.add_mutually_exclusive_group(required=True)
    g.add_argument("--text")
    g.add_argument("--msg-hex")
    g.add_argument("--hash", help="32-byte SHA-256 digest in hex")
    v.add_argument("--pub", help="public key: X||Y (64 bytes) or 04||X||Y (65 bytes)")
    v.add_argument("--qx")
    v.add_argument("--qy")
    v.add_argument("--priv", "--d", dest="d", help="private key (32 bytes hex); public key is derived from it")
    v.add_argument("--sig", help="signature R||S (64 bytes hex)")
    v.add_argument("--r")
    v.add_argument("--s")
    v.add_argument("--tamper", action="store_true", help="flip bit 0 of hash[0] before verifying")
    v.set_defaults(fn=do_verify)

    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()