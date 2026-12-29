//------------------------------------------------------------------------------

/// @file main.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#include <FreeRTOS.h>
#include <task.h>

#include <stm32f4xx.h>
#include <stm32f4xx_hal.h>

#include <hal.h>

#include <gui_manager.h>
#include <usb_manager.h>

//------------------------------------------------------------------------------
/* FreeRTOS hooks */

void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize)
{
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];

    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
                                    StackType_t **ppxTimerTaskStackBuffer,
                                    uint32_t *pulTimerTaskStackSize)
{
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

void vApplicationTickHook(void)
{   

}

void vApplicationMallocFailedHook(void)
{
    
}

void vApplicationIdleHook(void)
{
    __WFI();
}


void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{

}

void vAssertCalled(const char *pcFile, unsigned long ulLine)
{

}

//------------------------------------------------------------------------------
/* FreeRTOS real time stats */

void rts_timer_configure(void)
{

}

uint32_t rts_get_time_counter_value(void)
{
    return SysTick->VAL;
}

//------------------------------------------------------------------------------
/* FreeRTOS / HAL systick integration */

void SysTick_Handler(void)
{
    HAL_IncTick();

   if (xTaskGetSchedulerState() == taskSCHEDULER_NOT_STARTED)
       return;

    extern void SysTick_HandlerRTOS(void);

   SysTick_HandlerRTOS();
}

//------------------------------------------------------------------------------
/* SEGGER System View */

static void ssv_init(void)
{
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    SEGGER_SYSVIEW_Conf();
    SEGGER_SYSVIEW_Start();
}

//------------------------------------------------------------------------------
/* Managers IPC */

static void touch_detected_cb(bool touch_detected, uint16_t x, uint16_t y, bool barrel_sw, bool eraser_sw)
{
    usb_manager_send_pos(touch_detected, x, y, barrel_sw, eraser_sw);
}

//------------------------------------------------------------------------------
/* Tasks */

static void stats_task(void *pvParameters)
{
    uint8_t tasks_quantity = uxTaskGetNumberOfTasks();
    char buf[40 * tasks_quantity]; /* 40 bytes per task */
    HeapStats_t heap_stats;
    TaskStatus_t tasks_info[tasks_quantity];
    uint32_t total_run_time = 0;

    while (1)
    {
        vTaskGetRunTimeStats(buf);
        vPortGetHeapStats(&heap_stats);
        
        uxTaskGetSystemState(tasks_info, tasks_quantity, &total_run_time);

        /* log rts, heap, stack info */

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void led_task(void *pvParameters)
{
    while (1)
    {
        hal_led_toggle();
        SEGGER_SYSVIEW_PrintfTarget("LED BLINKED\n");
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void ui_task(void *pvParameters)
{
    gui_manager_init(touch_detected_cb);

    while (1)
    {
        gui_manager_process();
    }
};

//------------------------------------------------------------------------------

int main()
{
    NVIC_SetPriorityGrouping(0x00000003U);
    
    /* SYSCLK = 4 MHz, source: MSI, AHB presc = /1 → HCLK = 4 MHz APB1/APB2 presc = /1 → PCLK1 = PCLK2 = 4 MHz */
    SystemInit();
    SystemCoreClockUpdate();

    ssv_init();

    hal_init();

    usb_manager_init();

    xTaskCreate(stats_task, "STATS", 500, NULL, 1, NULL);
    xTaskCreate(led_task, "LED", 1024, NULL, 1, NULL);
    xTaskCreate(ui_task, "UI", 2048, NULL, 5, NULL);

    vTaskStartScheduler();

    while (1);

    return 0;
}

//------------------------------------------------------------------------------
