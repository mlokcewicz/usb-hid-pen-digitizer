# drivers target
add_library(drivers STATIC)

target_include_directories(drivers PUBLIC .)

target_sources(drivers PRIVATE
    pwr.c
    rcc.c
    flash.c
    dma.c
    exti.c
    fmc_sdram.c
    ltdc.c
    dma2d.c
)

target_link_libraries(drivers stm32f4xx_hal_driver)