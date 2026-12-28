//------------------------------------------------------------------------------

/// @file main.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#include <stm32f4xx.h>

#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

#include <lvgl/lvgl.h>

#include <usb_device.h>

#include <stm32f4xx_hal.h>

#include <is42S16400j.h>
#include <ili9341.h>
#include <stmpe811.h>

#include <pwr.h>
#include <rcc.h>
#include <flash.h>
#include <gpio.h>
#include <exti.h>
#include <fmc_sdram.h>
#include <sdram.h>
#include <ltdc.h>
#include <dma2d.h>

//------------------------------------------------------------------------------

__attribute__((section(".ext_ram"))) uint8_t disp_buf1[ILI9341_ACTIVE_WIDTH * ILI9341_ACTIVE_HEIGHT * 3];
__attribute__((section(".ext_ram"))) uint8_t disp_buf2[ILI9341_ACTIVE_WIDTH * ILI9341_ACTIVE_HEIGHT * 3];

//------------------------------------------------------------------------------

/* configSUPPORT_STATIC_ALLOCATION is set to 1, so the application must provide an
implementation of vApplicationGetIdleTaskMemory() to provide the memory that is
used by the Idle task. */
void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize)
{
    /* If the buffers to be provided to the Idle task are declared inside this
    function then they must be declared static - otherwise they will be allocated on
    the stack and so not exists after this function exits. */
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];

    /* Pass out a pointer to the StaticTask_t structure in which the Idle task's
    state will be stored. */
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;

    /* Pass out the array that will be used as the Idle task's stack. */
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;

    /* Pass out the size of the array pointed to by *ppxIdleTaskStackBuffer.
    Note that, as the array is necessarily of type StackType_t,
    configMINIMAL_STACK_SIZE is specified in words, not bytes. */
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

/* configSUPPORT_STATIC_ALLOCATION and configUSE_TIMERS are both set to 1, so the
application must provide an implementation of vApplicationGetTimerTaskMemory()
to provide the memory that is used by the Timer service task. */
void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
                                    StackType_t **ppxTimerTaskStackBuffer,
                                    uint32_t *pulTimerTaskStackSize)
{
    /* If the buffers to be provided to the Timer task are declared inside this
    function then they must be declared static - otherwise they will be allocated on
    the stack and so not exists after this function exits. */
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];

    /* Pass out a pointer to the StaticTask_t structure in which the Timer
    task's state will be stored. */
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;

    /* Pass out the array that will be used as the Timer task's stack. */
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;

    /* Pass out the size of the array pointed to by *ppxTimerTaskStackBuffer.
    Note that, as the array is necessarily of type StackType_t,
    configTIMER_TASK_STACK_DEPTH is specified in words, not bytes. */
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

static bool ltdc_io_init(void)
{
    /* LTDC RGB666 data and timing signals. */
    GPIO_CONFIG(C, 10, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* R2 */
    GPIO_CONFIG(B, 0, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);   /* R3 */
    GPIO_CONFIG(A, 11, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* R4 */
    GPIO_CONFIG(A, 12, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* R5 */
    GPIO_CONFIG(B, 1, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);   /* R6 */
    GPIO_CONFIG(G, 6, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* R7 */
    GPIO_CONFIG(A, 6, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* G2 */
    GPIO_CONFIG(G, 10, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);  /* G3 */
    GPIO_CONFIG(B, 10, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* G4 */
    GPIO_CONFIG(B, 11, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* G5 */
    GPIO_CONFIG(C, 7, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* G6 */
    GPIO_CONFIG(D, 3, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* G7 */
    GPIO_CONFIG(D, 6, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B2 */
    GPIO_CONFIG(G, 11, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* B3 */
    GPIO_CONFIG(G, 12, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);  /* B4 */
    GPIO_CONFIG(A, 3, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B5 */
    GPIO_CONFIG(B, 8, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B6 */
    GPIO_CONFIG(B, 9, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B7 */
    GPIO_CONFIG(A, 4, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* VSYNC */
    GPIO_CONFIG(C, 6, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* HSYNC */
    GPIO_CONFIG(F, 10, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* ENABLE */
    GPIO_CONFIG(G, 7, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* DOTCLK */

    return true;
}

void ltdc_reg_reloaded(void *arg)
{
    lv_display_flush_ready((lv_display_t *)arg);
}

//------------------------------------------------------------------------------

static struct ili9341_obj ili9341_1_obj;
static SPI_HandleTypeDef hspi5;

static bool ili9341_io_init(void)
{
    /* Preload idle levels before enabling the control outputs. */
    GPIO_SET(C, 2, 1);                                                                   /* CSX */
    GPIO_SET(D, 12, 1);                                                                  /* RDX */
    GPIO_SET(D, 13, 1);                                                                  /* WRX/DCX */
    GPIO_SET(F, 7, 0);                                                                   /* DCX/SCL */
    GPIO_SET(F, 9, 1);                                                                   /* SDA */
    GPIO_CONFIG(C, 2, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 0);  /* CSX  - SPI CS */
    GPIO_CONFIG(D, 12, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 0); /* RDX  - NOT used? */
    GPIO_CONFIG(D, 13, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 0); /* WRX/DCX Command / parameter? */
    GPIO_CONFIG(F, 7, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 5);   /* DCX/SCL - SPI5 SCK */
    GPIO_CONFIG(F, 9, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 5);   /* SDA  SPI5 MOSI + MISO */
    GPIO_CONFIG(D, 11, GPIO_MODE_IN, GPIO_OTYPE_PP, GPIO_OSPEED_LOW, GPIO_PUPD_NONE, 0); /* TE - Tearing out */

    __HAL_RCC_SPI5_CLK_ENABLE();

    hspi5.Instance = SPI5;
    hspi5.Init.Mode = SPI_MODE_MASTER;
    hspi5.Init.Direction = SPI_DIRECTION_1LINE;
    hspi5.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi5.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi5.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi5.Init.NSS = SPI_NSS_SOFT;
    hspi5.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
    hspi5.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi5.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi5.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi5.Init.CRCPolynomial = 10;
    if (HAL_SPI_Init(&hspi5) != HAL_OK)
        return false;

    return true;
}

static void ili9341_io_delay(uint32_t ms)
{
    HAL_Delay(ms);
}

static void ili9341_io_dcx_set(bool state)
{
    GPIO_SET(D, 13, state); // DCX
}

static bool ili9341_io_transmit(uint8_t *data, uint32_t len)
{
    GPIO_SET(C, 2, false); // CS
    
    bool res = (HAL_SPI_Transmit(&hspi5, data, len, 500) == HAL_OK);
    
    GPIO_SET(C, 2, true); // CS

    return res;
}

//------------------------------------------------------------------------------

static struct stmpe811_obj stmpe811_1_obj;
static I2C_HandleTypeDef hi2c3;
SemaphoreHandle_t touch_semph;

static void touch_exti_cb(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    
    xSemaphoreGiveFromISR(touch_semph, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

static bool stmpe811_io_init(void)
{
    GPIO_CONFIG(A, 15, GPIO_MODE_IN, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_PU, 0); 

    struct exti_cfg touch_exti_cfg =
    {
        .enable = true,
        .falling_edge = true,
        .rising_edge = false,
        .irq_priority = 14,
        .line = EXTI_LINE15,
        .port = EXTI_PORT_A,
        .line_cb = touch_exti_cb,
    };

    exti_config(&touch_exti_cfg);

    GPIO_CONFIG(C, 9, GPIO_MODE_AF, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 4);  
    GPIO_CONFIG(A, 8, GPIO_MODE_AF, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 4); 

    __HAL_RCC_I2C3_CLK_ENABLE();

    hi2c3.Instance = I2C3;
    hi2c3.Init.ClockSpeed = 100000;
    hi2c3.Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c3.Init.OwnAddress1 = 0;
    hi2c3.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c3.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c3.Init.OwnAddress2 = 0;
    hi2c3.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c3.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    if (HAL_I2C_Init(&hi2c3) != HAL_OK)
        return false;

    if (HAL_I2CEx_ConfigAnalogFilter(&hi2c3, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
        return false;

    if (HAL_I2CEx_ConfigDigitalFilter(&hi2c3, 0) != HAL_OK)
        return false;

    return true;
}

static bool stmpe811_io_read(uint8_t reg, uint8_t *data, uint32_t len)
{
    return HAL_I2C_Mem_Read(&hi2c3, STMPE811_I2C_ADDR, reg, sizeof(reg), data, len, 5000) == HAL_OK;
}

static bool stmpe811_io_write(uint8_t reg, uint8_t *data, uint32_t len)
{
    return HAL_I2C_Mem_Write(&hi2c3, STMPE811_I2C_ADDR, reg, sizeof(reg), data, len, 5000) == HAL_OK;
}

//------------------------------------------------------------------------------

SemaphoreHandle_t dma2d_semph;

void dma2d_finished(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    
    xSemaphoreGiveFromISR(dma2d_semph, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

//------------------------------------------------------------------------------

lv_obj_t * label;

static void my_flush_cb(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
    if (!lv_display_flush_is_last(display)) 
    {
        lv_display_flush_ready(display);
        return;
    }
    
    ltdc_set_frame_buf((uint32_t)px_map, display);
}

static void my_input_read_cb(lv_indev_t * indev, lv_indev_data_t * data)
{
    uint16_t x = 0;
    uint16_t y = 0;
    data->state = LV_INDEV_STATE_RELEASED;

    if (!stmpe811_get_data(&stmpe811_1_obj, &x, &y))
        return;
    
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = ILI9341_ACTIVE_WIDTH - 1 - (ILI9341_ACTIVE_WIDTH * x >> 12);
    data->point.y = ILI9341_ACTIVE_HEIGHT * y >> 12;

    char buf[100] = {0};
    sprintf(buf, "X: %ld, Y: %ld      ", data->point.x, data->point.y);
    lv_label_set_text(label, buf);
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
    touch_semph = xSemaphoreCreateBinary();
    dma2d_semph = xSemaphoreCreateBinary();

    usb_device_init();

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

    struct ltdc_cfg ltdc1_cfg = 
    {
        .hsync_width = ILI9341_HSYNC_WIDTH,
        .vsync_height = ILI9341_VSYNC_HEIGHT,
        .hbp = ILI9341_HBP,
        .vbp = ILI9341_VBP,
        .hfp = ILI9341_HFP,
        .vfp = ILI9341_VFP,
        .active_width = ILI9341_ACTIVE_WIDTH,
        .active_height = ILI9341_ACTIVE_HEIGHT,
        .hsync_active_hi = ILI9341_HSYNC_ACTIVE_HI,
        .vsync_active_hi = ILI9341_VSYNC_ACTIVE_HI,
        .de_active_hi = ILI9341_DE_ACTIVE_HI,
        .pixel_clock_inverted = ILI9341_PIXEL_CLOCK_INVERTED,

        .pixel_format = LTDC_PF_RGB888,
        .bpp = 3,
        .frame_buffer_addr = (uint32_t)disp_buf1,
        .irq_priority = 15,
        .io_init = ltdc_io_init,
        .reg_reloaded = ltdc_reg_reloaded,
    };

    ltdc_init(&ltdc1_cfg);

    struct ili9341_cfg ili9341_1_cfg = 
    {
        .io_init = ili9341_io_init,
        .io_delay = ili9341_io_delay,
        .dcx_set = ili9341_io_dcx_set,
        .io_transmit = ili9341_io_transmit,
    };

    ili9341_init(&ili9341_1_obj, &ili9341_1_cfg);

    uint32_t lines = 320;
    uint32_t line_len = 240;

    uint32_t len = lines * line_len;
    uint8_t *addr = (uint8_t*)disp_buf1;

    // for (uint32_t i = 0; i < len; i++)
    // {
    //     *(addr++) = 0xFF; // B
    //     *(addr++) = 0x00; // G
    //     *(addr++) = 0x00; // R
    // }
    uint32_t i = 0;
    for (; i < lines / 3 * line_len; i++)
    {
        *(addr++) = 0xFF; // B
        *(addr++) = 0x00; // G
        *(addr++) = 0x00; // R
    }
    for (; i < 2 * lines / 3 * line_len; i++)
    {
        *(addr++) = 0x00; // B
        *(addr++) = 0xFF; // G
        *(addr++) = 0x00; // R
    }
    for (; i < len; i++)
    {
        *(addr++) = 0x00; // B
        *(addr++) = 0x00; // G
        *(addr++) = 0xFF; // R
    }

    extern const uint8_t img[];
    // memcpy((uint8_t*)FMC_SDRAM_BANK2_ADDR, img, 3 * 320 * 240);

    dma2d_init(dma2d_finished, 15);

    struct dms2d_fill_cfg dma2d_fill_config = 
    {
        .dst = disp_buf1,
        .lines = 250,
        .pixels_per_line = 200,
        .dst_line_offset = 240 - 200,
        .pixel_format = DMA2D_OUTPUT_PF_RGB888,
        .alha = 0,
        .r = 0xFF,
        .g = 0xFF,
        .b = 0x00,
    };

    dma2d_fill(&dma2d_fill_config);
    xSemaphoreTake(dma2d_semph, 1000);

    struct dms2d_copy_cfg dma2d_copy_config = 
    {
        .src = img,
        .dst = disp_buf1,
        .pixel_format = DMA2D_INPUT_PF_RGB888,
        .lines = 160,
        .pixels_per_line = 120,
        .src_line_offset = 240 - 120,
        .dst_line_offset = 240 - 120,
    };

    dma2d_copy(&dma2d_copy_config);
    xSemaphoreTake(dma2d_semph, 1000);

    struct dms2d_blend_cfg dma2d_blend_config = 
    {
        .src = img,
        .dst = disp_buf1,
        .src_pixel_format = DMA2D_INPUT_PF_RGB888,
        .dst_pixel_format = DMA2D_OUTPUT_PF_RGB888,
        .overide_src_alpha = true,
        .src_alpha = 125,
        .lines = 180,
        .pixels_per_line = 140,
        .src_line_offset = 240 - 140,
        .dst_line_offset = 240 - 140,
    };

    dma2d_blend(&dma2d_blend_config);
    xSemaphoreTake(dma2d_semph, 1000);

    struct stmpe811_cfg stmpe811_1_cfg = 
    {
        .io_init = stmpe811_io_init,
        .io_read = stmpe811_io_read,
        .io_write = stmpe811_io_write,

        .fifo_threshold = 1,
        .average_ctrl = STMPE811_AC_8_SAMPLES,
        .touch_detect_delay = STMPE811_TDD_1MS,
        .settling_time = STMPE811_ST_1MS,
        .tracking_idx = STMPE811_TI_32,

        .irq_edge_mode = true,
        .irq_rising_edge_hi_level = false,
        .irq_en = true,
    };  

    stmpe811_init(&stmpe811_1_obj, &stmpe811_1_cfg);

    // while (1) {vTaskDelay(500);};

    lv_init();
    lv_tick_set_cb(xTaskGetTickCount);
    lv_display_t *disp = lv_display_create(ILI9341_ACTIVE_WIDTH, ILI9341_ACTIVE_HEIGHT);
    lv_display_set_buffers(disp, disp_buf1, disp_buf2, sizeof(disp_buf1), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(disp, my_flush_cb);

    /* Polling mode */
    lv_indev_t *indev = lv_indev_create();     
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_input_read_cb); 

    /* Update the input device's running mode to LV_INDEV_MODE_EVENT */
    lv_indev_set_mode(indev, LV_INDEV_MODE_EVENT);

    label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello LVGL!");

    lv_obj_t * screen = lv_screen_active();
    /* Tap a day to select it; use the header arrows to jump between months. */
    lv_obj_t * calendar = lv_calendar_create(screen);
    lv_obj_set_size(calendar, 230, 200);
    lv_obj_set_align(calendar, LV_ALIGN_CENTER);
    lv_calendar_set_today_year(calendar, 2026);
    lv_calendar_set_today_month(calendar, 5);
    lv_calendar_set_today_day(calendar, 15);
    lv_calendar_set_shown_year(calendar, 2026);
    lv_calendar_set_shown_month(calendar, 5);
    lv_calendar_add_header_arrow(calendar);

    while (1)
    {
        uint32_t time_till_next = lv_timer_handler();

        /*If there is nothing to do now, check again a little bit later.*/
        if (time_till_next == LV_NO_TIMER_READY)
            time_till_next = LV_DEF_REFR_PERIOD; /* 33 ms by default in lv_conf.h */

        lv_sleep_ms(time_till_next);

        if (xSemaphoreTake(touch_semph, 0) == pdTRUE)
        {
            stmpe811_clear_irq(&stmpe811_1_obj);

            /* Call this anywhere you want to read the input device */
            lv_indev_read(indev);
        }
    }
};

#include <stm32f4xx_hal.h>
#include <usbd_core.h>
#include <usbd_customhid.h>

typedef struct __attribute__((packed))
{
    uint8_t  report_id;
    uint8_t  flags;
    uint16_t x;
    uint16_t y;
} pen_report_t;

#define PEN_TIP_SWITCH     (1U << 0)
#define PEN_IN_RANGE       (1U << 1)
#define PEN_BARREL_SWITCH  (1U << 2)

extern USBD_HandleTypeDef hUsbDeviceHS;

void pen_test(void)
{
	static uint8_t report[6];

    report[0] = 1;
    report[1] = 0x03; // Tip Switch + In Range

    for (uint16_t x = 12000; x <= 20000; x += 100)
    {
        report[2] = x & 0xFF;
        report[3] = x >> 8;
        report[4] = 0x00;
        report[5] = 0x40;

        USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, report, 6);
        HAL_Delay(20);
    }

    report[1] = 0x00; // Pen up

    USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, report, 6);
}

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
			pen_test();
			HAL_Delay(2000);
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

    xTaskCreate(led_task, "LED", 1024, NULL, 1, NULL);
    xTaskCreate(ui_task, "UI", 2048, NULL, 1, NULL);
    xTaskCreate(stats_task, "STATS", 300, NULL, 1, NULL);

    vTaskStartScheduler();

    while (1);

    return 0;
}

//------------------------------------------------------------------------------
