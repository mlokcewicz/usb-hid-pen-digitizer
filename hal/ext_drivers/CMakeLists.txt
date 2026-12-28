# ext_drivers target
add_library(ext_drivers STATIC)

target_include_directories(ext_drivers PUBLIC .)

target_sources(ext_drivers PRIVATE
    sdram.c
    ili9341.c
    stmpe811.c
)

target_link_libraries(ext_drivers stm32f4xx_hal_driver)
target_link_libraries(ext_drivers drivers)
