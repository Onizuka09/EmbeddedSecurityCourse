# CryptoHW_Lab: Hardware Crypto Accelerators on STM32U585
Hands-on lab that uses the **hardware crypto peripherals** of the STM32U585 (AES, HASH, PKA, RNG). Results are printed over a UART and verified on a PC using `stm32_crypto_tool` scritps.

- STM32CubeIDE 2.2.0
- STM32CubeMX 6.18.1

## Project layout

```
├── Core
│   ├── Inc
│   ├── Src
│   └── Startup
├── Crypto                          # Contains the labs
│   ├── Inc
│   │   ├── aes_test.h
│   │   ├── crypto_callback.h       # HASH, PKA interrupt callbacks definitions. 
│   │   ├── ecc_test.h
│   │   ├── hash_test.h
│   │   ├── rng_test.h
│   │   └── rsa_test.h
│   └── Src
│       ├── aes_test.c              # Lab 1 and Lab 2 implemetation
│       ├── crypto_callbacks.c      # HASH, PKA interrupt callbacks implemetation. 
│       ├── ecc_test.c              # Lab 6  implemetation 
│       ├── hash_test.c             # Lab 4  implemetation 
│       ├── rng_test.c              # Lab 3  implemetation 
│       └── rsa_test.c              # Lab 5  implemetation 
├── Drivers
├── readme.md
├── STM32U585AIIXQ_FLASH.ld
├── STM32U585AIIXQ_RAM.ld
├── U5_HW_Crypto_Accel_Lab Debug.launch
└── U5_HW_Crypto_Accel_Lab.ioc
```
- In the main file we call:

```
main()
 ├─ HAL_Init, SystemClock_Config, Periph init
 └─ USER CODE: 
        Test_AES_ECB()               → aes_test.c    
        Test_TRNG()                  → rng_test.c    
        sha256_test()                → hash_test.c   
        Test_RSA_Modular_exponent()  → rsa_test.c    
        ECC_PKA_key_gen()            → ecc_test.c    
        ECC_DSA_test()               → ecc_test.c    

```


## Project configuration
- Under security enable:
    - RNG
    - CRYP
    - PKA and enabled **PKA global interrupt**
    - HASH and enable **HASH global interrupt**

- Also activate **USART1** (PA9, PA10) as Asynchronous mode. This is used for logging. On the B-U585I-IOT02A discovery kit these two pins are connected to the on-board ST-LINK virtual COM port. 
> The PKA is only enabled, when the RNG is enabled.<br>
> The project is created with **TrustZone disabled**



