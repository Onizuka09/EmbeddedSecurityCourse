# CryptoLib_Lab: Software Crypto using X-Cube-CryptoLib on STM32F407
Hands-on lab that uses the **X-CUBE-CRYPTOLIB** ST crypto library on the STM32F407-DISC1. 
Results are printed over a **Serial wire debugger** and verified on a PC using `stm32_crypto_tool` scritps.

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
├── Middlewares                     # includes the STM32Cryptographic library
├── readme.md
├── CryptoLib_Lab Debug.launch
├── CryptoLib_Lab.ioc
├── STM32F407VGTX_FLASH.ld
└── STM32F407VGTX_RAM.ld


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
- Enable serial wire debugger in CubeMX. 
- The steps to add the library to Cube project are mentioned in the presnetation. 



### Working with serial wire debugger 
- We can use one of the features in the Cortex-M debugger and enable ITM. This will help to logging using printf using serial wire viewer.
> This feature is availble on CORTEX-M4 and further.

- In `main.c` we add: 
```C
int __io_putchar(int ch) {
	 ITM_SendChar(ch);
	return ch;
}
```
- to be able to see the logs, in debugger settings enbale serial wire viewer:
![SWV enable](../../../Pics/serial_wire_viewer.png)

- launch debugger session

- Go to window->show view->SWV -> SWV ITM data console: Enable ITM port 0
![SWV config](../../../Pics/serial_wire_viewer_params.png)

- The console is avialable now: hit resume to view the logs
![SWV result](../../../Pics/SWV_res.png)



