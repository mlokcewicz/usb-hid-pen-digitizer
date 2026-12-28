# external targets

# cmsis_5 target
add_library(cmsis_5 INTERFACE)

target_include_directories(cmsis_5 INTERFACE CMSIS_5/CMSIS/Core/Include)

# cmsis_device_l4_target
add_library(cmsis_device_f4 STATIC)

target_compile_definitions(cmsis_device_f4 PUBLIC -DSTM32F429xx HSE_VALUE=8000000U)

target_include_directories(cmsis_device_f4 PUBLIC cmsis_device_f4/Include)

aux_source_directory(cmsis_device_f4/Source/Templates CMSIS_DEVICE_F4_SRC)
target_sources(cmsis_device_f4 PRIVATE ${CMSIS_DEVICE_F4_SRC})

target_link_libraries(cmsis_device_f4 cmsis_5)

# freertos_kernel target
# add_library(freertos_kernel STATIC)

# target_include_directories(freertos_kernel PUBLIC FreeRTOS-Kernel/include)
# target_include_directories(freertos_kernel PUBLIC FreeRTOS-Kernel/portable/GCC/ARM_CM4F)

# aux_source_directory(FreeRTOS-Kernel FREERTOS_KERNEL_SRC)
# aux_source_directory(FreeRTOS-Kernel/portable/GCC/ARM_CM4F FREERTOS_KERNEL_SRC)
# list(APPEND FREERTOS_KERNEL_SRC FreeRTOS-Kernel/portable/MemMang/heap_4.c)
# target_sources(freertos_kernel PRIVATE ${FREERTOS_KERNEL_SRC})

# set_target_properties(freertos_kernel PROPERTIES EXCLUDE_FROM_ALL True)

# stm32f4hal kernel target
add_library(stm32f4xx_hal_driver STATIC)

target_include_directories(stm32f4xx_hal_driver PUBLIC stm32f4xx_hal_driver/Inc)

aux_source_directory(stm32f4xx_hal_driver/Src STM32F4XX_HAL_DRIVER_SRC)
target_sources(stm32f4xx_hal_driver PRIVATE ${STM32F4XX_HAL_DRIVER_SRC})

target_link_libraries(stm32f4xx_hal_driver cmsis_device_f4)

# stm32mw-usb-device kernel target
add_library(stm32_mw_usb_device STATIC)

target_include_directories(stm32_mw_usb_device PUBLIC 
    stm32-mw-usb-device/Core/Inc
    stm32-mw-usb-device/Class/MSC/Inc
)

target_sources(stm32_mw_usb_device PRIVATE 
    stm32-mw-usb-device/Core/Src/usbd_ioreq.c
    stm32-mw-usb-device/Core/Src/usbd_core.c
    stm32-mw-usb-device/Core/Src/usbd_ctlreq.c

    stm32-mw-usb-device/Class/MSC/Src/usbd_msc_bot.c
    stm32-mw-usb-device/Class/MSC/Src/usbd_msc_data.c
    stm32-mw-usb-device/Class/MSC/Src/usbd_msc_scsi.c
    stm32-mw-usb-device/Class/MSC/Src/usbd_msc.c
)

target_link_libraries(stm32_mw_usb_device cmsis_device_f4)

# lvgl target
set(LV_BUILD_CONF_DIR ${CMAKE_SOURCE_DIR}/app)

add_subdirectory(lvgl)

target_link_libraries(lvgl PRIVATE 
    freertos_kernel_patched 
    segger_system_view 
    cmsis_device_f4
)

target_compile_options(lvgl PRIVATE 
    -Wno-error=enum-conversion    
    -Wno-enum-conversion    
)