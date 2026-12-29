//------------------------------------------------------------------------------

/// @file hal.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "hal.h"

#include <stdint.h>

#include <pwr.h>
#include <rcc.h>
#include <flash.h>
#include <gpio.h>
#include <exti.h>
#include <fmc_sdram.h>
#include <sdram.h>
#include <ltdc.h>

#include <is42S16400j.h>
#include <ili9341.h>
#include <stmpe811.h>

#include <stm32f4xx_hal.h>
#include <stm32f4xx.h>

//------------------------------------------------------------------------------

static_assert(HAL_DISP_WIDTH == ILI9341_ACTIVE_WIDTH, "Exported display width does not match internal width");
static_assert(HAL_DISP_HEIGHT == ILI9341_ACTIVE_HEIGHT, "Exported display height does not match internal height");

//------------------------------------------------------------------------------
/* HAL definitions */

#define HAL_PWR_VOLTAGE_SCALING_RANGE PWR_VOLTAGE_SCALING_RANGE1
#define HAL_PWR_OVERDRIVE_MODE true
#define HAL_FLASH_LATENCY 5

//------------------------------------------------------------------------------
/* Display buffers */

__attribute__((section(".ext_ram"))) uint8_t disp_buf1[ILI9341_ACTIVE_WIDTH * ILI9341_ACTIVE_HEIGHT * 3];
__attribute__((section(".ext_ram"))) uint8_t disp_buf2[ILI9341_ACTIVE_WIDTH * ILI9341_ACTIVE_HEIGHT * 3];

//------------------------------------------------------------------------------
/* External RAM */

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
/* LTDC */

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

__weak void hal_ltdc_reg_reloaded_cb(void *arg)
{

}

//------------------------------------------------------------------------------
/* DMA2D */

__weak void hal_dma2d_transfer_complete_cb(void)
{

}

void DMA2D_IRQHandler(void)
{
    if (DMA2D->ISR & DMA2D_ISR_TCIF)
    {
        DMA2D->IFCR = DMA2D_IFCR_CTCIF;
        
        hal_dma2d_transfer_complete_cb();
    }
}

//------------------------------------------------------------------------------

/* ILI9341 Display */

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
/* STMPE811 touch controller */

struct stmpe811_obj stmpe811_1_obj;
static I2C_HandleTypeDef hi2c3;

__weak void hal_touch_exti_cb(void)
{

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
        .line_cb = hal_touch_exti_cb,
    };

    exti_config(&touch_exti_cfg);

    GPIO_CONFIG(C, 9, GPIO_MODE_AF, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 4);  
    GPIO_CONFIG(A, 8, GPIO_MODE_AF, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 4); 

    __HAL_RCC_I2C3_CLK_ENABLE();

    hi2c3.Instance = I2C3;
    hi2c3.Init.ClockSpeed = 400000;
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

bool hal_init(void)
{
    GPIO_CONFIG(G, 13, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_LOW, GPIO_PUPD_NONE, 0);

    NVIC_SetPriority(DMA2D_IRQn, 6);

    if (HAL_Init() != HAL_OK)
        return false;
    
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

    pwr_init(HAL_PWR_VOLTAGE_SCALING_RANGE, HAL_PWR_OVERDRIVE_MODE);
    flash_set_latency(HAL_FLASH_LATENCY);
    
    if (!rcc_init(&rcc_cfg))
        return false;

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
        return false;
        
    if (!sdram_init(&sdram_cfg))
        return false;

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
        .reg_reloaded = hal_ltdc_reg_reloaded_cb,
    };

    if (!ltdc_init(&ltdc1_cfg))
        return false;

    struct ili9341_cfg ili9341_1_cfg = 
    {
        .io_init = ili9341_io_init,
        .io_delay = ili9341_io_delay,
        .dcx_set = ili9341_io_dcx_set,
        .io_transmit = ili9341_io_transmit,
    };

    if (!ili9341_init(&ili9341_1_obj, &ili9341_1_cfg))
        return false;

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

    if (!stmpe811_init(&stmpe811_1_obj, &stmpe811_1_cfg))
        return false;

    return true;
}

void hal_led_toggle(void)
{
    GPIO_TOGGLE(G, 13);
}

uint8_t *hal_get_display_buf(uint8_t idx)
{
    if (idx > 1)
        return NULL;

    uint8_t *bufs[] = {disp_buf1, disp_buf2};
    
    return bufs[idx];
}

size_t hal_get_display_buf_size(uint8_t idx)
{
    if (idx > 1)
        return 0;

    size_t sizes[] = {sizeof(disp_buf1), sizeof(disp_buf2)};
    
    return sizes[idx];
}

void hal_set_display_frame_buf(uint32_t buf_addr, void *reg_reloaded_arg)
{
    ltdc_set_frame_buf(buf_addr, reg_reloaded_arg);
}

bool hal_get_touch_data(bool *touch_detected, uint16_t *x, uint16_t *y)
{
    stmpe811_clear_irq(&stmpe811_1_obj);

    return stmpe811_get_data(&stmpe811_1_obj, touch_detected, x, y, false);
}

//------------------------------------------------------------------------------
