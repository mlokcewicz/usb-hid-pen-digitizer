# digital-pen 

USB digital pen based on SMT32F29I-DISC1 evaluation board with preview capabilty on 2,4" TFT LCD.


## Tools

* CMake 3.20.0
* Ninja 1.11.1 
* Arm GNU Toolchain 13.2.rel1 (Build arm-13.7) 13.2.1 20231009
* SEGGER J-Link Software V7.96k
* OpenOCD v0.12.0-i686-w64-mingw32 (optional)
* STSW-LINK009 v2.0.2 (optional)

## External libraries

* CMSIS_5 5.9.0
* cmsis_device_f4 v2.6.10
* FreeRTOS-Kernel V10.4.6 wich SEGGER System View patch
* stm32f4xx_hal_driver v1.8.6
* stm32-mw-usb-device v2.11.7
* LVGL v9.6.1
* SystemView v332

## Apply template

```
Copy all the files without external/submodule_name

cd external

git submodule add https://github.com/ARM-software/CMSIS_5.git
git submodule add https://github.com/STMicroelectronics/cmsis_device_l4.git
git submodule add https://github.com/FreeRTOS/FreeRTOS-Kernel.git
git submodule add https://github.com/STMicroelectronics/stm32l4xx_hal_driver.git

git submodule update --init --recursive
```

## Build

### Generate ninja files
`cmake --preset <hw_version>_<config>`

### Build project
`cmake --build --preset <hw_version>_<config>`
