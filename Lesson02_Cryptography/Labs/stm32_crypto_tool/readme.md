# stm32_crypto_tool

Python utilities to **verify on a laptop** the cryptographic operations performed on the STM32 boards . Run the operation on the board, copy the output (keys, plaintext, ciphertext, signature...) and check it here against a reference implementation.

## Contents

| File | Purpose |
|------|---------|
| `aes_tool.py` | Verify / reproduce AES encryption and decryption |
| `rsa_tool.py` | Verify / reproduce RSA encryption, decryption and signatures / generates RSA keys|
| `ecc_tool.py` | Verify elliptic-curve operations (e.g. ECDSA signatures) |
| `requirements.txt` | Python dependencies |




## Usage
- install the requirements 
```bash
cd Chap02_Crypto/Labs/stm32_crypto_tool
python3 -m venv venv
source venv/bin/activate          # Windows: venv\Scripts\activate
pip install -r requirements.txt
```

> Requires Python 3.10 or later.

- Each script documents its own options:

```bash
python3 aes_tool.py --help
python3 rsa_tool.py --help
python3 ecc_tool.py --help
```

Typical workflow:

1. Run the test on the STM32 and read the result from the serial terminal.
2. Run the matching script with the same inputs (key, IV, message...).
3. Compare its output with what the board printed. They must be identical (for deterministic operations such as AES or RSA with fixed padding) or the verification must succeed (for signatures).

### rsa_tool.py 
- it generates `rsa_keys`. 
The keys in `rsa_keys/` are shared with the firmware: `rsa_keys.h` is the C version of `private.pem` / `public.pem`. 
> **Warning:** these keys are for teaching and testing only. Never use them in production.

