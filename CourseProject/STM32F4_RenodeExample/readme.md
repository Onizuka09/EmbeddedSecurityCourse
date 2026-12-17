# STM32F4_RenodeExample 
- This is an example project on STM32F407 MCU that imports X-CUBE-CRYPTOLIB to perform AES crypto operation and tests the firmware using renode. <br>
- This is for people who do not own and STM32 board. <br>
- The project was created using CubeMX and uses CMake.<br>
- However it is possible to use STM32CubeIDE project, import the library as shown in the course, build the project using the IDE. A Debug directory is created where an `.elf` file is generated. You can use that and follow this guide. <br>

## Renode overview 
Renode is an open-source simulation framework from Antmicro for running and debugging embedded software on virtual hardware. Instead of flashing a physical board, you describe a machine (CPU, memory, peripherals) and run your real, unmodified firmware binary on it.

For more information:<br>
- [Renode documentation](https://renode.readthedocs.io/en/latest/index.html)
- [Getting Started with STM32F4 Emulation using Renode](https://medium.com/@phancuong/getting-started-with-stm32f4-emulation-using-renode-f6cb158d27d1)
## Project configuration 
- LED red configred as output (PD14) 
- USART2 for logging (PA2 and PA3)
- RNG is enabled 

## Toolochain setup: 
To build the project  we use the GNU ARM toochain. We  rely the one toolchain by  provided by ST called [cubeCTL](https://www.st.com/en/development-tools/stm32cubeclt.html): it contains all the necessary packages that we need, at this time of the article we are using : 
-  CubeProgrammer CLI
-  GNU arm toochain 
-  SVD files usfeull for debugging.
-  GDB server
-  build system (ninja, cmake and make)
The cubeCTL package is jus a bash script
```bash
# unzip
$ unzip stm32cubeclt_1.22-Lin-Deb-x86_64.sh.zip
# change the permision 
$ chmod +x stm32cubeclt_1.22-Lin-Deb-x86_64.sh
# execute with sudo, during the installation accept the licences.  
$ sudo ./stm32cubeclt_1.22-Lin-Deb-x86_64.sh
# finally the package is installed under /opt/st
$ ls /opt/st/stm32cubeclt_1.22.0/
CMake                Ninja              STM32CubeCLT_metadata.sh
GNU-tools-for-STM32  st-arm-clang       STM32CubeProgrammer
jre                  STLink-gdb-server  STM32target-mcu
Make                 STLinkUpgrade.sh   STMicroelectronics_CMSIS_SVD
```
> note that cubeCTL also installs `st-util` package.

- To be able to use the insatlled tools, we have to add them to the system. In linux this is possible by pasting this to the `.bashrc` file.
```bash
export PATH="/opt/st/stm32cubeclt_1.22.0/STM32CubeProgrammer/bin:$PATH"
export PATH="/opt/st/stm32cubeclt_1.22.0/GNU-tools-for-STM32/bin:$PATH"
export PATH="/opt/st/stm32cubeclt_1.22.0/Ninja/bin:$PATH"
export PATH="/opt/st/stm32cubeclt_1.22.0/CMake/bin:$PATH"
export PATH="/opt/st/stm32cubeclt_1.22.0/Make/bin:$PATH"
export PATH="/opt/st/stm32cubeclt_1.22.0/STLin-gdb-server/bin:$PATH" 
export PATH="/opt/st/stm32cubeclt_1.22.0/st-arm-clang/bin:$PATH"
export PATH="/opt/st/stm32cubeclt_1.22.0:$PATH"
```
## Installing renode
- Get the latest portable Renode 1.17.1 Renode release from [github](https://github.com/renode/renode/releases/tag/v1.17.1)
```bash
mkdir ~/renode_portable
tar xvf  renode-1.17.1.linux-portable.tar.gz -C renode_portable --strip-components=1
```
- add renode to system path in `.bashrc` 
```bash
export PATH="~/renode_portable:$PATH"
```
- to start renode run, it will open a terminal where you can ran renode commands 
```bash
renode
```

## Building the project 
- building using cmake
```bash
cd STM32F4_RenodeExample
cmake -S . -DCMAKE_TOOLCHAIN_FILE=cmake/gcc-arm-none-eabi.cmake  -B build 
cmake --build build 
```
- If you have the board juste for testing, you cna flash the program using `STM32_CubeProgrammer_CLI`
```bash
STM32_Programmer_CLI -c port=SWD -w build/STM32F4_RenodeExample.elf -v -rst
```
## Running the firmware using Renode 
- in the terminal launch renode, a terminal is launched
```bash
renode 
```
- Inside the Renode terminal, create a machine
```bash
mach create
```
- Load STM32 platform, in our case stm32f4_discorvery
```bash
machine LoadPlatformDescription @platforms/boards/stm32f4_discovery.repl
```
- Load other peripherals (Red LED PD14) attached to the MCU
```bash
machine LoadPlatformDescription @renode/simulation_peripherals.repl
```

- Load the firmware 
```bash
sysbus LoadELF @build/STM32F4_RenodeExample.elf
```
- launch a uart terminal 
```bash
showAnalyzer sysbus.usart2
```
- start the program 
```bash
start
```
- Read LED status PD14 (run this multiple times)
```bash
sysbus.gpioPortD.redLed State
```
- We can also enable logging to see every change to the state of the LED
```bash
logLevel -1 sysbus.gpioPortD.redLed
```


![alt text](../../Pics/renodeLEDStatus.png)

- to quit renode launch 
```bash
quit
```

- This is the renode terminal

![alt text](../../Pics/renode_term.png)

- This is the uart terminal 

![alt text](../../Pics/renode_logs.png)

- To make things easier, you run with the a script directly:

```bash
renode renode/run_firmware.resc
```

## Denugging the firmware using renode
- open the project in vscode
```bash
cd STM32F4_RenodeExample
code . 
```
- It is also possible to debug the firmware using renode
- First run the renode script for debugging, two terminals are opened: one is renode terminal and the other is uart console. 
```bash
renode renode/debug_firmware.resc
```
- In VSCode launch the debug session:

![alt text](../../Pics/renode_debug_vscode.png)

1- In VSCode go to Run and Debug.<br> 
2- Set a break point at main. <br>
3- Launch the debug session. <br>
4- Debug control panel appear to step through the code (Step into/Setp out ....). 

**To reset** the debug session:
- terminate the debug session
- quit the renode session

These are the VSCode extension used:
- we are using the Cortex-Debug by `marus25`, version 1.12.1:`marus25.cortex-debug`
- CMake Tools, version `1.23.52`: `ms-vscode.cmake-tools`
- C/C++ Extension Pack `1.5.1`:`ms-vscode.cpptools-extension-pack`