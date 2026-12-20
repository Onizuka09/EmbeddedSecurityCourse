# Lesson 2: Cryptography on Embedded Devices

This Lesson covers the cryptographic primitives used in embedded security and how to run them on STM32 microcontrollers, both in software (crypto library) and with the hardware accelerators of the chip.

## Structure

```
Lesson02_Crypto/
├── Labs/                                 #   Hands-on labs 
│   ├── CryptoLib_Lab/                    #   Software crypto library on STM32F407
│   ├── CryptoHW_Lab/                     #   Hardware crypto accelerators on STM32U585
│   ├── resources/                        #   header file contains keys and definitions used during the Lab. 
│   └── stm32_crypto_tool/                #   Python utility scripts used to verify lab results
├── Quiz_1_chap2.pdf                      #   Chapter quiz
├── EmbeddedSecurity-Chapter~2.pptx       #   presnetation for lesson 2 (pdf)
└── EmbeddedSecurity-Chapter~2.pptx       #   presnetation for lesson 2 (pptx) 
```

## Topics
- Symmertric cryptography (DES, 3DES, AES)
- Asymmetric cryptography: RSA, elliptic curves (ECC, ECDSA) and digital signartue
- Hash functions (SHA-256, ...)
- Random number generation (RNG)
- ST Cryptography support (hardware and softaware)
- STM32U858 Hardware cryptography support 
- STM32 X-Cube-CryptoLib
- Hands-on labs 
## Labs

See the [Labs README](Labs/readme.md) for the description of each lab, the target boards and how to run them.

## Next
Continue with [Lesson 3: Static protections ](../Lesson03_StaticProtections/readme.md).