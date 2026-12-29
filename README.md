# usb-hid-pen-digitizer 

USB HID pen digitizer based on SMT32F29I-DISC1 evaluation board with preview capabilty on 2,4" TFT LCD.

## Capabilities

* USB enumeration as a HID digitizer with pen support
* Drawing using a touchscreen controlled by the STMPE811
* Drawing preview on a 2.4-inch TFT LCD driven by LTDC, with the framebuffer stored in external SDRAM
* Barrel and eraser switches handling
* GUI built with LVGL and accelerated by DMA2D

| Evaluation board | OneNote |
| :---: | :---: |
| <img src="img/display2.JPG" alt="USB HID pen digitizer evaluation board" height="328"> | <img src="img/onennote.png" alt="USB HID pen digitizer drawing in OneNote" height="328"> |

## USB HID report descriptor

The device exposes a Digitizers / Pen application collection with a Stylus physical collection. Its input report uses report ID 1 and has the following layout:

| Byte | Field | Description |
| --- | --- | --- |
| 0 | Report ID | `1` |
| 1, bit 0 | Tip Switch | Pen tip contact |
| 1, bit 1 | In Range | Pen is in range |
| 1, bit 2 | Barrel Switch | Barrel button state |
| 1, bit 3 | Eraser Switch | Eraser state |
| 1, bits 4–7 | Padding | Reserved constant bits |
| 2–3 | X | 16-bit absolute coordinate, logical range 0–32767, physical maximum 36.6 mm |
| 4–5 | Y | 16-bit absolute coordinate, logical range 0–32767, physical maximum 48.8 mm |

Coordinates are transmitted least significant byte first. The descriptor is defined in [`usbd_customhid_if.c`](hal/platforms/v0.0.1/usbd_customhid_if.c).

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
