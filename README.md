# digital-pen 

USB digital pen based on SMT32F29I-DISC1 evaluation board with preview capabilty on 2,4" TFT LCD.

## Capabilities

* USB enumeration as a HID digitizer with pen support
* Drawing using a touchscreen controlled by the STMPE811
* Drawing preview on a 2.4-inch TFT LCD driven by LTDC, with the framebuffer stored in external SDRAM
* Ability to erase previously drawn content
* GUI built with LVGL and accelerated by DMA2D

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

## Build

### Generate ninja files
`cmake --preset <hw_version>_<config>`

### Build project
`cmake --build --preset <hw_version>_<config>`
