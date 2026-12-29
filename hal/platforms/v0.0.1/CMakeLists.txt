# platform target
add_library(platform STATIC)

target_include_directories(platform PUBLIC .)

aux_source_directory(. PLATFORM_SRC)
target_sources(platform PRIVATE ${PLATFORM_SRC})

target_link_libraries(platform 
    startup
    drivers
    ext_drivers
    stm32f4xx_hal_driver
    stm32_mw_usb_device
)
