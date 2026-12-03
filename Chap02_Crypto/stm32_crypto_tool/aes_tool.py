#!/usr/bin/env python3
"""
aes_tool.py - AES-ECB helper that mirrors Test_AES_ECB() on the STM32 lab.

Examples
  # Encrypt text (PKCS#7 padded)
  python aes_tool.py encrypt --key deadbeefdeadbeefdeadbeefdeadbeef --text "Hello World!"

  # Decrypt a ciphertext printed by the board
  python aes_tool.py decrypt --key deadbeefdeadbeefdeadbeefdeadbeef \
         --cipher 5f9901a07619c4f782ddfb6db028f9ed
"""
import argparse
import re
import sys

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes


def parse_hex(s: str) -> bytes:
    s = s.strip()
    tokens = [t for t in re.split(r"[\s,;:]+", s) if t]
    if len(tokens) > 1 and all(t.lower().startswith("0x") for t in tokens):
        tokens = [t[2:].zfill(8) for t in tokens]  # printf("%X") drops leading zeros
    else:
        tokens = [t[2:] if t.lower().startswith("0x") else t for t in tokens]
    h = "".join(tokens)
    if len(h) % 2:
        raise ValueError("odd number of hex digits")
    return bytes.fromhex(h)


def pkcs7_pad(data: bytes, block: int = 16) -> bytes:
    n = block - (len(data) % block)  # same value the firmware memset()s with
    return data + bytes([n]) * n


def pkcs7_unpad(data: bytes) -> bytes:
    n = data[-1]
    if 1 <= n <= 16 and data.endswith(bytes([n]) * n):
        return data[:-n]
    return data  # not padded / not PKCS#7 -> return as is


def check_key(key: bytes):
    if len(key) not in (16, 24, 32):
        sys.exit(f"error: key must be 16/24/32 bytes, got {len(key)}")


def ecb(key: bytes, data: bytes, encrypt: bool) -> bytes:
    check_key(key)
    if len(data) % 16:
        sys.exit(f"error: data length ({len(data)}) is not a multiple of 16 "
                 f"(use --pad pkcs7 when encrypting)")
    c = Cipher(algorithms.AES(key), modes.ECB())
    op = c.encryptor() if encrypt else c.decryptor()
    return op.update(data) + op.finalize()


def words_c(b: bytes) -> str:
    return ", ".join("0x%08X" % int.from_bytes(b[i:i + 4], "big") for i in range(0, len(b), 4))


def do_encrypt(a):
    key = parse_hex(a.key)
    pt = a.text.encode() if a.text is not None else parse_hex(a.hex)
    if a.pad == "pkcs7":
        pt = pkcs7_pad(pt)
    ct = ecb(key, pt, True)
    print("Plaintext (padded) :", pt.hex())
    print("Ciphertext (hex)   : 0x" + ct.hex().upper())
    print("Ciphertext (words) :", words_c(ct))
    print("C array            : { " + ", ".join("0x%02X" % x for x in ct) + " }")


def do_decrypt(a):
    key = parse_hex(a.key)
    ct = parse_hex(a.cipher)
    pt = ecb(key, ct, False)
    if a.pad == "pkcs7":
        pt = pkcs7_unpad(pt)
    print("Plaintext (hex)    :", pt.hex())
    try:
        print("Plaintext (text)   :", pt.decode())
    except UnicodeDecodeError:
        print("Plaintext (text)   : <not valid UTF-8>")



def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    e = sub.add_parser("encrypt", help="encrypt a message")
    e.add_argument("--key", required=True)
    g = e.add_mutually_exclusive_group(required=True)
    g.add_argument("--text")
    g.add_argument("--hex")
    e.add_argument("--pad", choices=["pkcs7", "none"], default="pkcs7")
    e.set_defaults(fn=do_encrypt)

    d = sub.add_parser("decrypt", help="decrypt a ciphertext (e.g. from the board)")
    d.add_argument("--key", required=True)
    d.add_argument("--cipher", required=True)
    d.add_argument("--pad", choices=["pkcs7", "none"], default="pkcs7")
    d.set_defaults(fn=do_decrypt)
    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()