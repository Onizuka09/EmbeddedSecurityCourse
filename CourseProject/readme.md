# Course Project
Course evaluation project. 
## Contents

| File | Description |
|------|-------------|
| `Mini_projet_Securite_embarque.pdf` | Project statement |
| STM32F4_RenodeExample| Example project using renode  |

## Overview

Design a TPM-like system (Trusted Platform Module) on an STM32 that provides cryptography services.
Read the PDF statement carefully before starting.
You can use any STM32 device available. 

## Architecture
The system has two parts:
- a bootloader (launches the application) 
- a user application (provides the crypto service).

![project_arch](../Pics/project_architecture.png)

### Bootloader 
The bootloader provides these functions (requirements):
- initialize and configure the system clock
- Log the system version
- Jump to the application

It can also include these functionality (optional):
- Authenticate and verify the application
- Verify the security option bytes
- Perform a secure firmware update
- Configuration shell, entered by pressing a push button during boot:
- Read / erase / write flash
- Enable / disable a security option byte 
### User application 
The user application includes these fucntionalities (requirements): 
- LED heartbeat to show the system is alive
- UART shell giving the user the access to request the crypto service
- Crypto service doing two or more of:
    - AES encryption / decryption (key stored in STM32 flash)
    - Hashing (SHA-256, SHA-224)
    - True random number generation (TRNG)
    - Digital signature verification (public key stored in the device)

Optionlly, the crypto services cab be isolated using MPU:
- The services runs in priviliged mode
- Using the MPU configure the necessary regions for the service to run. 

> Note: <br>
> The MPU is supported in CORTEX-M3 and further. The M0 and M0+ do not support the MPU<br>
> **IMPORTANT** use the X-CUBE-CRYPTOLIB to perform the crypto operations.