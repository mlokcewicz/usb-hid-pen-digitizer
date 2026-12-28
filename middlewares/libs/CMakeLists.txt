# libs targets

# segger_system_view target
add_library(segger_system_view STATIC)

target_include_directories(segger_system_view PUBLIC SystemView_Src_V332/Config)
target_include_directories(segger_system_view PUBLIC SystemView_Src_V332/Sample/FreeRTOSV10.4)
target_include_directories(segger_system_view PUBLIC SystemView_Src_V332/SEGGER)

target_include_directories(segger_system_view PUBLIC FreeRTOS-KernelPatchedSSV/include)
target_include_directories(segger_system_view PUBLIC FreeRTOS-KernelPatchedSSV/portable/GCC/ARM_CM4F)

aux_source_directory(SystemView_Src_V332/Sample/FreeRTOSV10.4/Config/Cortex-M/ SSV_SRC)
aux_source_directory(SystemView_Src_V332/Sample/FreeRTOSV10.4 SSV_SRC)
aux_source_directory(SystemView_Src_V332/SEGGER/ SSV_SRC)
list(APPEND SSV_SRC SystemView_Src_V332/SEGGER/Syscalls/SEGGER_RTT_Syscalls_GCC.c)
list(APPEND SSV_SRC SystemView_Src_V332/SEGGER/SEGGER_RTT_ASM_ARMv7M.S) # CMake bug - do not collects ASM files
target_sources(segger_system_view PRIVATE ${SSV_SRC})

# freetos_kernel_patched target
add_library(freertos_kernel_patched STATIC)

target_include_directories(freertos_kernel_patched PUBLIC FreeRTOS-KernelPatchedSSV/include)
target_include_directories(freertos_kernel_patched PUBLIC FreeRTOS-KernelPatchedSSV/portable/GCC/ARM_CM4F)

target_include_directories(freertos_kernel_patched PUBLIC SystemView_Src_V332/Config)
target_include_directories(freertos_kernel_patched PUBLIC SystemView_Src_V332/Sample/FreeRTOSV10.4)
target_include_directories(freertos_kernel_patched PUBLIC SystemView_Src_V332/SEGGER)

aux_source_directory(FreeRTOS-KernelPatchedSSV FREERTOS_KERNEL_PATCHED_SRC)
aux_source_directory(FreeRTOS-KernelPatchedSSV/portable/GCC/ARM_CM4F FREERTOS_KERNEL_PATCHED_SRC)
list(APPEND FREERTOS_KERNEL_PATCHED_SRC FreeRTOS-KernelPatchedSSV/portable/MemMang/heap_4.c)
target_sources(freertos_kernel_patched PRIVATE ${FREERTOS_KERNEL_PATCHED_SRC})

# fatfs target
add_library(fatfs STATIC)

target_include_directories(fatfs PUBLIC ff15/source)
target_sources(fatfs PUBLIC
    ff15/source/ff.c
    ff15/source/ffunicode.c 
)