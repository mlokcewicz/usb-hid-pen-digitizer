//------------------------------------------------------------------------------

/// @file main.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#include <stm32f4xx.h>
#include <stm32f4xx_hal.h>

#include <FreeRTOS.h>
#include <task.h>

#include <usb_device.h>

#include <pwr.h>
#include <rcc.h>
#include <flash.h>
#include <gpio.h>
#include <fmc_sdram.h>
#include <sdram.h>
#include <is42S16400j.h>


#include <gui_manager.h>

//------------------------------------------------------------------------------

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
    HAL_IncTick();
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

/* Define empty function to block SysTick init by HAL before FreeRTOS is running */
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
    uwTickFreq = HAL_TICK_FREQ_1KHZ;

    return HAL_OK;
}

//------------------------------------------------------------------------------

void rts_timer_configure(void)
{

}

uint32_t rts_get_time_counter_value(void)
{
    return SysTick->VAL;
}

//------------------------------------------------------------------------------

static void ssv_init(void)
{
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    SEGGER_SYSVIEW_Conf();
    SEGGER_SYSVIEW_Start();
}

//------------------------------------------------------------------------------

static bool fmc_sdram_io_init(void)
{
    GPIO_CONFIG(F, 0, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 1, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 2, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 3, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 4, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 5, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 11, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 12, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 13, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 14, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(F, 15, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(C, 0, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(G, 0, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(G, 1, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(G, 4, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(G, 5, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(G, 8, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(G, 15, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(E, 0, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 1, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 7, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 8, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 9, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 10, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 11, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 12, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 13, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 14, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(E, 15, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(D, 0, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(D, 1, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(D, 8, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(D, 9, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(D, 10, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(D, 14, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(D, 15, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(B, 5, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(B, 6, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    return true;
};

uint32_t fmc_sdram_get_tick(void)
{
    return HAL_GetTick();
}

static bool sdram_send_cmd(struct sdram_cmd *cmd, uint32_t timeout)
{
    struct fmc_cmd fmc_cmd =
    {
        .cmd_mode = (enum fmc_sdram_cmd_mode)cmd->cmd_mode,
        .cmd_target = FMC_SDRAM_CMD_TARGET_BANK_2,
        .auto_refresh_number = cmd->auto_refresh_number,
        .mode_register_definition = cmd->mode_register_definition,
    };

    return fmc_sdram_send_cmd(&fmc_cmd, timeout);
}

static void sdram_set_refresh_rate(uint32_t refresh_rate)
{
    fmc_sdram_set_refresh_rate(refresh_rate - 20U);
}

//------------------------------------------------------------------------------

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

static void ui_task(void *pvParameters)
{
    gui_manager_process();
};

// void __unused pen_test(void)
// {
// 	static uint8_t report[6];

//     report[0] = 1;
//     report[1] = 0x03; // Tip Switch + In Range

//     for (uint16_t x = 12000; x <= 20000; x += 100)
//     {
//         report[2] = x & 0xFF;
//         report[3] = x >> 8;
//         report[4] = 0x00;
//         report[5] = 0x40;

//         USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, report, 6);
//         HAL_Delay(20);
//     }

//     report[1] = 0x00; // Pen up

//     USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, report, 6);
// }

static void led_task(void *pvParameters)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    while(!(RCC->AHB1ENR & RCC_AHB1ENR_GPIOGEN));

    GPIOG->MODER &= ~GPIO_MODER_MODE13;  // clear mode register for GPIOA pin 5
    GPIOG->MODER |= GPIO_MODER_MODE13_0; // set mode register general puprpose output

    GPIOG->OTYPER &= ~(GPIO_OTYPER_OT_13);    // set output type  to push-pull
    GPIOG->PUPDR &= ~(GPIO_PUPDR_PUPD13_Msk); // disable pull-up and pull-down

    GPIOA->BSRR = (1 << 5); // set bit

    while (1)
    {
        GPIOG->ODR ^= 1 << 13;
        vTaskDelay(pdMS_TO_TICKS(1000));
        SEGGER_SYSVIEW_PrintfTarget("LED BLINKED\n");

        		// static uint8_t pen_down[] = { 1, 0x03, 0x00, 0x40, 0x00, 0x40 };
		// static uint8_t pen_up[] = { 1, 0x00, 0x00, 0x40, 0x00, 0x40 };

		// if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET) 
        {
//			USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, pen_down, 6);
//			HAL_Delay(100);
//			USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, pen_up, 6);
			// pen_test();
			// HAL_Delay(2000);
		}
    }
}



//------------------------------------------------------------------------------

int main()
{
    NVIC_SetPriorityGrouping(0x00000003U);
    
    /* SYSCLK = 4 MHz, source: MSI, AHB presc = /1 → HCLK = 4 MHz APB1/APB2 presc = /1 → PCLK1 = PCLK2 = 4 MHz */
    SystemInit();
    SystemCoreClockUpdate();

    ssv_init();

    HAL_Init();
    
    struct rcc_config rcc_cfg = 
    {
        .hse_on = true,
        .hse_bypass = true,
        .sysclk_source = RCC_CFGR_SW_PLL,
        .ahb_presc = RCC_CFGR_HPRE_DIV1,
        .apb1_presc = RCC_CFGR_PPRE1_DIV4,
        .apb2_presc = RCC_CFGR_PPRE2_DIV2,
        .pll.main_pll_on = true,
        .pll.pllsrc = RCC_PLLCFGR_PLLSRC_HSE,
        .pll.pllm = 4,
        .pll.plln = 168,
        .pll.pllp = RCC_PLLP_2,
        .pll.pllq = 7,

        /* LTDC Pixel clock 6,5 MHz */
        .pll.pll_sai_on = true,
        .pll.pll_sai_r = 2,
        .pll.pll_sai_n = 52,
        .pll.pll_sai_div_r = RCC_PLLSAI_DIVR_8,
    };

    pwr_init(PWR_VOLTAGE_SCALING_RANGE1, true);
    flash_set_latency(5);
    rcc_init(&rcc_cfg);

    SystemCoreClockUpdate();

     struct fmc_cfg fmc_cfg =
    {
        .bank = FMC_SDRAM_BANK_2,
        .column_bits_number = FMC_SDRAM_COL_BITS_NUM_8,
        .row_bits_number = FMC_SDRAM_ROW_BITS_NUM12,
        .memory_data_width = FMC_SDRAM_MEMORY_BUS_WIDTH_16,
        .internal_bnank_number = FMC_SDRAM_INTERNAL_BANKS_NUM_4,
        .cas_latency = FMC_SDRAM_CAS_LATENCY3,
        .write_protection = FMC_SDRAM_WRITE_PROTECTION_DIS,
        .sd_clock_period = FMC_SDRAM_CLOCK_PERIOD2,
        .read_burst = FMC_SDRAM_RBURST_EN,
        .read_pipe_delay = FMC_SDRAM_RPIPE_DELAY1,
        .load_to_active_delay = 2,
        .exit_self_refresh_delay = 7,
        .self_refresh_time = 4,
        .row_cycle_delay = 7,
        .write_recovery_time = 3,
        .rp_delay = 2,
        .rcd_delay = 2,
        .io_init = fmc_sdram_io_init,
        .get_tick = fmc_sdram_get_tick,
    };

    struct sdram_cfg sdram_cfg =
    {
        .refresh_number = IS42S16400J_REFRESH_NUMBER,
        .mode_register_definition = IS42S16400J_MODE_REGISTER(IS42S16400J_BURST_LENGTH_1, IS42S16400J_BURST_TYPE_SEQUENTIAL, IS42S16400J_CAS_LATENCY_3, IS42S16400J_WRITE_BURST_MODE_SINGLE),
        .refresh_period_ms = IS42S16400J_REFRESH_PERIOD_MS,
        .rows = IS42S16400J_ROWS,
        .sdram_clk = SystemCoreClock / 2U,
        .send_cmd = sdram_send_cmd,
        .set_refresh_rate = sdram_set_refresh_rate,
        .delay = HAL_Delay,
    };

    if (!fmc_sdram_init(&fmc_cfg))
        asm("bkpt 1");

    if (!sdram_init(&sdram_cfg))
        asm("bkpt 1");

    xTaskCreate(led_task, "LED", 1024, NULL, 1, NULL);
    xTaskCreate(ui_task, "UI", 2048, NULL, 1, NULL);
    xTaskCreate(stats_task, "STATS", 300, NULL, 1, NULL);

    vTaskStartScheduler();

    while (1);

    return 0;
}

//------------------------------------------------------------------------------
