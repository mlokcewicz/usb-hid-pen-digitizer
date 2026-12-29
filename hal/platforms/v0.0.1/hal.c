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

static_assert(HAL_DISP_WIDTH == ILI9341_ACTIVE_WIDTH_LANDSCAPE, "Exported display width does not match internal width");
static_assert(HAL_DISP_HEIGHT == ILI9341_ACTIVE_HEIGHT_LANDSCAPE, "Exported display height does not match internal height");

//------------------------------------------------------------------------------
/* HAL definitions */

#define HAL_PWR_VOLTAGE_SCALING_RANGE			PWR_VOLTAGE_SCALING_RANGE1
#define HAL_PWR_OVERDRIVE_MODE					true
#define HAL_FLASH_LATENCY						5

#define HAL_RCC_HSE_ON							true
#define HAL_RCC_HSE_BYPASS						true
#define HAL_RCC_SYSCLK_SOURCE					RCC_CFGR_SW_PLL
#define HAL_RCC_AHB_PRESC						RCC_CFGR_HPRE_DIV1
#define HAL_RCC_APB1_PRESC						RCC_CFGR_PPRE1_DIV4
#define HAL_RCC_APB2_PRESC						RCC_CFGR_PPRE2_DIV2
#define HAL_RCC_PLL_MAIN_PLL_ON					true
#define HAL_RCC_PLL_PLLSRC						RCC_PLLCFGR_PLLSRC_HSE
#define HAL_RCC_PLL_PLLM						4
#define HAL_RCC_PLL_PLLN						168
#define HAL_RCC_PLL_PLLP						RCC_PLLP_2
#define HAL_RCC_PLL_PLLQ						7
#define HAL_RCC_PLL_PLL_SAI_ON					true
#define HAL_RCC_PLL_PLL_SAI_R					2
#define HAL_RCC_PLL_PLL_SAI_N					52
#define HAL_RCC_PLL_PLL_SAI_DIV_R				RCC_PLLSAI_DIVR_8

#define HAL_FMC_PF0_PORT						F
#define HAL_FMC_PF0_PIN							0
#define HAL_FMC_PF1_PORT						F
#define HAL_FMC_PF1_PIN							1
#define HAL_FMC_PF2_PORT						F
#define HAL_FMC_PF2_PIN							2
#define HAL_FMC_PF3_PORT						F
#define HAL_FMC_PF3_PIN							3
#define HAL_FMC_PF4_PORT						F
#define HAL_FMC_PF4_PIN							4
#define HAL_FMC_PF5_PORT						F
#define HAL_FMC_PF5_PIN							5
#define HAL_FMC_PF11_PORT						F
#define HAL_FMC_PF11_PIN						11
#define HAL_FMC_PF12_PORT						F
#define HAL_FMC_PF12_PIN						12
#define HAL_FMC_PF13_PORT						F
#define HAL_FMC_PF13_PIN						13
#define HAL_FMC_PF14_PORT						F
#define HAL_FMC_PF14_PIN						14
#define HAL_FMC_PF15_PORT						F
#define HAL_FMC_PF15_PIN						15
#define HAL_FMC_PC0_PORT						C
#define HAL_FMC_PC0_PIN							0
#define HAL_FMC_PG0_PORT						G
#define HAL_FMC_PG0_PIN							0
#define HAL_FMC_PG1_PORT						G
#define HAL_FMC_PG1_PIN							1
#define HAL_FMC_PG4_PORT						G
#define HAL_FMC_PG4_PIN							4
#define HAL_FMC_PG5_PORT						G
#define HAL_FMC_PG5_PIN							5
#define HAL_FMC_PG8_PORT						G
#define HAL_FMC_PG8_PIN							8
#define HAL_FMC_PG15_PORT						G
#define HAL_FMC_PG15_PIN						15
#define HAL_FMC_PE0_PORT						E
#define HAL_FMC_PE0_PIN							0
#define HAL_FMC_PE1_PORT						E
#define HAL_FMC_PE1_PIN							1
#define HAL_FMC_PE7_PORT						E
#define HAL_FMC_PE7_PIN							7
#define HAL_FMC_PE8_PORT						E
#define HAL_FMC_PE8_PIN							8
#define HAL_FMC_PE9_PORT						E
#define HAL_FMC_PE9_PIN							9
#define HAL_FMC_PE10_PORT						E
#define HAL_FMC_PE10_PIN						10
#define HAL_FMC_PE11_PORT						E
#define HAL_FMC_PE11_PIN						11
#define HAL_FMC_PE12_PORT						E
#define HAL_FMC_PE12_PIN						12
#define HAL_FMC_PE13_PORT						E
#define HAL_FMC_PE13_PIN						13
#define HAL_FMC_PE14_PORT						E
#define HAL_FMC_PE14_PIN						14
#define HAL_FMC_PE15_PORT						E
#define HAL_FMC_PE15_PIN						15
#define HAL_FMC_PD0_PORT						D
#define HAL_FMC_PD0_PIN							0
#define HAL_FMC_PD1_PORT						D
#define HAL_FMC_PD1_PIN							1
#define HAL_FMC_PD8_PORT						D
#define HAL_FMC_PD8_PIN							8
#define HAL_FMC_PD9_PORT						D
#define HAL_FMC_PD9_PIN							9
#define HAL_FMC_PD10_PORT						D
#define HAL_FMC_PD10_PIN						10
#define HAL_FMC_PD14_PORT						D
#define HAL_FMC_PD14_PIN						14
#define HAL_FMC_PD15_PORT						D
#define HAL_FMC_PD15_PIN						15
#define HAL_FMC_PB5_PORT						B
#define HAL_FMC_PB5_PIN							5
#define HAL_FMC_PB6_PORT						B
#define HAL_FMC_PB6_PIN							6

#define HAL_LTDC_R2_PORT						C
#define HAL_LTDC_R2_PIN							10
#define HAL_LTDC_R3_PORT						B
#define HAL_LTDC_R3_PIN							0
#define HAL_LTDC_R4_PORT						A
#define HAL_LTDC_R4_PIN							11
#define HAL_LTDC_R5_PORT						A
#define HAL_LTDC_R5_PIN							12
#define HAL_LTDC_R6_PORT						B
#define HAL_LTDC_R6_PIN							1
#define HAL_LTDC_R7_PORT						G
#define HAL_LTDC_R7_PIN							6
#define HAL_LTDC_G2_PORT						A
#define HAL_LTDC_G2_PIN							6
#define HAL_LTDC_G3_PORT						G
#define HAL_LTDC_G3_PIN							10
#define HAL_LTDC_G4_PORT						B
#define HAL_LTDC_G4_PIN							10
#define HAL_LTDC_G5_PORT						B
#define HAL_LTDC_G5_PIN							11
#define HAL_LTDC_G6_PORT						C
#define HAL_LTDC_G6_PIN							7
#define HAL_LTDC_G7_PORT						D
#define HAL_LTDC_G7_PIN							3
#define HAL_LTDC_B2_PORT						D
#define HAL_LTDC_B2_PIN							6
#define HAL_LTDC_B3_PORT						G
#define HAL_LTDC_B3_PIN							11
#define HAL_LTDC_B4_PORT						G
#define HAL_LTDC_B4_PIN							12
#define HAL_LTDC_B5_PORT						A
#define HAL_LTDC_B5_PIN							3
#define HAL_LTDC_B6_PORT						B
#define HAL_LTDC_B6_PIN							8
#define HAL_LTDC_B7_PORT						B
#define HAL_LTDC_B7_PIN							9
#define HAL_LTDC_VSYNC_PORT						A
#define HAL_LTDC_VSYNC_PIN						4
#define HAL_LTDC_HSYNC_PORT						C
#define HAL_LTDC_HSYNC_PIN						6
#define HAL_LTDC_ENABLE_PORT					F
#define HAL_LTDC_ENABLE_PIN						10
#define HAL_LTDC_DOTCLK_PORT					G
#define HAL_LTDC_DOTCLK_PIN						7

#define HAL_ILI9341_CSX_PORT					C
#define HAL_ILI9341_CSX_PIN						2
#define HAL_ILI9341_RDX_PORT					D
#define HAL_ILI9341_RDX_PIN						12
#define HAL_ILI9341_DCX_PORT					D
#define HAL_ILI9341_DCX_PIN						13
#define HAL_ILI9341_SCK_PORT					F
#define HAL_ILI9341_SCK_PIN						7
#define HAL_ILI9341_SDA_PORT					F
#define HAL_ILI9341_SDA_PIN						9
#define HAL_ILI9341_TE_PORT						D
#define HAL_ILI9341_TE_PIN						11

#define HAL_TOUCH_INT_PORT						A
#define HAL_TOUCH_INT_PIN						15
#define HAL_TOUCH_INT_EXTI_LINE					EXTI_LINE15
#define HAL_TOUCH_INT_EXTI_PORT					EXTI_PORT_A
#define HAL_TOUCH_SDA_PORT						C
#define HAL_TOUCH_SDA_PIN						9
#define HAL_TOUCH_SCL_PORT						A
#define HAL_TOUCH_SCL_PIN						8

#define HAL_LED_PORT							G
#define HAL_LED_PIN								13

//------------------------------------------------------------------------------
/* Display buffers */

__attribute__((section(".ext_ram"))) uint8_t disp_buf1[ILI9341_ACTIVE_WIDTH_LANDSCAPE * ILI9341_ACTIVE_HEIGHT_LANDSCAPE * 3];
__attribute__((section(".ext_ram"))) uint8_t disp_buf2[ILI9341_ACTIVE_WIDTH_LANDSCAPE * ILI9341_ACTIVE_HEIGHT_LANDSCAPE * 3];
__attribute__((section(".ext_ram"))) uint8_t disp_buf3[ILI9341_ACTIVE_WIDTH_LANDSCAPE * ILI9341_ACTIVE_HEIGHT_LANDSCAPE * 3];

//------------------------------------------------------------------------------
/* External RAM */

static bool fmc_sdram_io_init(void)
{
    GPIO_CONFIG(HAL_FMC_PF0_PORT, HAL_FMC_PF0_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF1_PORT, HAL_FMC_PF1_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF2_PORT, HAL_FMC_PF2_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF3_PORT, HAL_FMC_PF3_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF4_PORT, HAL_FMC_PF4_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF5_PORT, HAL_FMC_PF5_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF11_PORT, HAL_FMC_PF11_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF12_PORT, HAL_FMC_PF12_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF13_PORT, HAL_FMC_PF13_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF14_PORT, HAL_FMC_PF14_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PF15_PORT, HAL_FMC_PF15_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(HAL_FMC_PC0_PORT, HAL_FMC_PC0_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(HAL_FMC_PG0_PORT, HAL_FMC_PG0_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PG1_PORT, HAL_FMC_PG1_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PG4_PORT, HAL_FMC_PG4_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PG5_PORT, HAL_FMC_PG5_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PG8_PORT, HAL_FMC_PG8_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PG15_PORT, HAL_FMC_PG15_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(HAL_FMC_PE0_PORT, HAL_FMC_PE0_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE1_PORT, HAL_FMC_PE1_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE7_PORT, HAL_FMC_PE7_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE8_PORT, HAL_FMC_PE8_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE9_PORT, HAL_FMC_PE9_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE10_PORT, HAL_FMC_PE10_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE11_PORT, HAL_FMC_PE11_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE12_PORT, HAL_FMC_PE12_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE13_PORT, HAL_FMC_PE13_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE14_PORT, HAL_FMC_PE14_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PE15_PORT, HAL_FMC_PE15_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(HAL_FMC_PD0_PORT, HAL_FMC_PD0_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PD1_PORT, HAL_FMC_PD1_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PD8_PORT, HAL_FMC_PD8_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PD9_PORT, HAL_FMC_PD9_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PD10_PORT, HAL_FMC_PD10_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PD14_PORT, HAL_FMC_PD14_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PD15_PORT, HAL_FMC_PD15_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

    GPIO_CONFIG(HAL_FMC_PB5_PORT, HAL_FMC_PB5_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);
    GPIO_CONFIG(HAL_FMC_PB6_PORT, HAL_FMC_PB6_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 12);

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
    GPIO_CONFIG(HAL_LTDC_R2_PORT, HAL_LTDC_R2_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* R2 */
    GPIO_CONFIG(HAL_LTDC_R3_PORT, HAL_LTDC_R3_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);   /* R3 */
    GPIO_CONFIG(HAL_LTDC_R4_PORT, HAL_LTDC_R4_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* R4 */
    GPIO_CONFIG(HAL_LTDC_R5_PORT, HAL_LTDC_R5_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* R5 */
    GPIO_CONFIG(HAL_LTDC_R6_PORT, HAL_LTDC_R6_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);   /* R6 */
    GPIO_CONFIG(HAL_LTDC_R7_PORT, HAL_LTDC_R7_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* R7 */
    GPIO_CONFIG(HAL_LTDC_G2_PORT, HAL_LTDC_G2_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* G2 */
    GPIO_CONFIG(HAL_LTDC_G3_PORT, HAL_LTDC_G3_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);  /* G3 */
    GPIO_CONFIG(HAL_LTDC_G4_PORT, HAL_LTDC_G4_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* G4 */
    GPIO_CONFIG(HAL_LTDC_G5_PORT, HAL_LTDC_G5_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* G5 */
    GPIO_CONFIG(HAL_LTDC_G6_PORT, HAL_LTDC_G6_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* G6 */
    GPIO_CONFIG(HAL_LTDC_G7_PORT, HAL_LTDC_G7_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* G7 */
    GPIO_CONFIG(HAL_LTDC_B2_PORT, HAL_LTDC_B2_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B2 */
    GPIO_CONFIG(HAL_LTDC_B3_PORT, HAL_LTDC_B3_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* B3 */
    GPIO_CONFIG(HAL_LTDC_B4_PORT, HAL_LTDC_B4_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 9);  /* B4 */
    GPIO_CONFIG(HAL_LTDC_B5_PORT, HAL_LTDC_B5_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B5 */
    GPIO_CONFIG(HAL_LTDC_B6_PORT, HAL_LTDC_B6_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B6 */
    GPIO_CONFIG(HAL_LTDC_B7_PORT, HAL_LTDC_B7_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* B7 */
    GPIO_CONFIG(HAL_LTDC_VSYNC_PORT, HAL_LTDC_VSYNC_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* VSYNC */
    GPIO_CONFIG(HAL_LTDC_HSYNC_PORT, HAL_LTDC_HSYNC_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* HSYNC */
    GPIO_CONFIG(HAL_LTDC_ENABLE_PORT, HAL_LTDC_ENABLE_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14); /* ENABLE */
    GPIO_CONFIG(HAL_LTDC_DOTCLK_PORT, HAL_LTDC_DOTCLK_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_VHI, GPIO_PUPD_NONE, 14);  /* DOTCLK */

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
    GPIO_SET(HAL_ILI9341_CSX_PORT, HAL_ILI9341_CSX_PIN, 1);                                                                   /* CSX */
    GPIO_SET(HAL_ILI9341_RDX_PORT, HAL_ILI9341_RDX_PIN, 1);                                                                  /* RDX */
    GPIO_SET(HAL_ILI9341_DCX_PORT, HAL_ILI9341_DCX_PIN, 1);                                                                  /* WRX/DCX */
    GPIO_SET(HAL_ILI9341_SCK_PORT, HAL_ILI9341_SCK_PIN, 0);                                                                   /* DCX/SCL */
    GPIO_SET(HAL_ILI9341_SDA_PORT, HAL_ILI9341_SDA_PIN, 1);                                                                   /* SDA */
    GPIO_CONFIG(HAL_ILI9341_CSX_PORT, HAL_ILI9341_CSX_PIN, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 0);  /* CSX  - SPI CS */
    GPIO_CONFIG(HAL_ILI9341_RDX_PORT, HAL_ILI9341_RDX_PIN, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 0); /* RDX  - NOT used? */
    GPIO_CONFIG(HAL_ILI9341_DCX_PORT, HAL_ILI9341_DCX_PIN, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 0); /* WRX/DCX Command / parameter? */
    GPIO_CONFIG(HAL_ILI9341_SCK_PORT, HAL_ILI9341_SCK_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 5);   /* DCX/SCL - SPI5 SCK */
    GPIO_CONFIG(HAL_ILI9341_SDA_PORT, HAL_ILI9341_SDA_PIN, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 5);   /* SDA  SPI5 MOSI + MISO */
    GPIO_CONFIG(HAL_ILI9341_TE_PORT, HAL_ILI9341_TE_PIN, GPIO_MODE_IN, GPIO_OTYPE_PP, GPIO_OSPEED_LOW, GPIO_PUPD_NONE, 0); /* TE - Tearing out */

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
    GPIO_SET(HAL_ILI9341_DCX_PORT, HAL_ILI9341_DCX_PIN, state); // DCX
}

static bool ili9341_io_transmit(uint8_t *data, uint32_t len)
{
    GPIO_SET(HAL_ILI9341_CSX_PORT, HAL_ILI9341_CSX_PIN, false); // CS
    
    bool res = (HAL_SPI_Transmit(&hspi5, data, len, 500) == HAL_OK);
    
    GPIO_SET(HAL_ILI9341_CSX_PORT, HAL_ILI9341_CSX_PIN, true); // CS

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
    GPIO_CONFIG(HAL_TOUCH_INT_PORT, HAL_TOUCH_INT_PIN, GPIO_MODE_IN, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_PU, 0);

    struct exti_cfg touch_exti_cfg =
    {
        .enable = true,
        .falling_edge = true,
        .rising_edge = false,
        .irq_priority = 14,
        .line = HAL_TOUCH_INT_EXTI_LINE,
        .port = HAL_TOUCH_INT_EXTI_PORT,
        .line_cb = hal_touch_exti_cb,
    };

    exti_config(&touch_exti_cfg);

    GPIO_CONFIG(HAL_TOUCH_SDA_PORT, HAL_TOUCH_SDA_PIN, GPIO_MODE_AF, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 4);
    GPIO_CONFIG(HAL_TOUCH_SCL_PORT, HAL_TOUCH_SCL_PIN, GPIO_MODE_AF, GPIO_OTYPE_OD, GPIO_OSPEED_HI, GPIO_PUPD_NONE, 4);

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
    GPIO_CONFIG(HAL_LED_PORT, HAL_LED_PIN, GPIO_MODE_OUT, GPIO_OTYPE_PP, GPIO_OSPEED_LOW, GPIO_PUPD_NONE, 0);

    NVIC_SetPriority(DMA2D_IRQn, 6);

    if (HAL_Init() != HAL_OK)
        return false;
    
    struct rcc_config rcc_cfg = 
    {
        .hse_on = HAL_RCC_HSE_ON,
        .hse_bypass = HAL_RCC_HSE_BYPASS,
        .sysclk_source = HAL_RCC_SYSCLK_SOURCE,
        .ahb_presc = HAL_RCC_AHB_PRESC,
        .apb1_presc = HAL_RCC_APB1_PRESC,
        .apb2_presc = HAL_RCC_APB2_PRESC,
        .pll.main_pll_on = HAL_RCC_PLL_MAIN_PLL_ON,
        .pll.pllsrc = HAL_RCC_PLL_PLLSRC,
        .pll.pllm = HAL_RCC_PLL_PLLM,
        .pll.plln = HAL_RCC_PLL_PLLN,
        .pll.pllp = HAL_RCC_PLL_PLLP,
        .pll.pllq = HAL_RCC_PLL_PLLQ,

        /* LTDC Pixel clock 6,5 MHz */
        .pll.pll_sai_on = HAL_RCC_PLL_PLL_SAI_ON,
        .pll.pll_sai_r = HAL_RCC_PLL_PLL_SAI_R,
        .pll.pll_sai_n = HAL_RCC_PLL_PLL_SAI_N,
        .pll.pll_sai_div_r = HAL_RCC_PLL_PLL_SAI_DIV_R,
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
        .active_width = ILI9341_ACTIVE_WIDTH_LANDSCAPE,
        .active_height = ILI9341_ACTIVE_HEIGHT_LANDSCAPE,
        .signal_width = ILI9341_SIGNAL_WIDTH,
        .signal_height = ILI9341_SIGNAL_HEIGHT,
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

        .landscape_orientation = true,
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
    GPIO_TOGGLE(HAL_LED_PORT, HAL_LED_PIN);
}

uint8_t *hal_get_display_buf(uint8_t idx)
{
    if (idx > 2)
        return NULL;

    uint8_t *bufs[] = {disp_buf1, disp_buf2, disp_buf3};
    
    return bufs[idx];
}

size_t hal_get_display_buf_size(uint8_t idx)
{
    if (idx > 2)
        return 0;

    size_t sizes[] = {sizeof(disp_buf1), sizeof(disp_buf2), sizeof(disp_buf3)};
    
    return sizes[idx];
}

void hal_set_display_frame_buf(uint32_t buf_addr, void *reg_reloaded_arg)
{
    ltdc_set_frame_buf(buf_addr, reg_reloaded_arg);
}

bool hal_get_touch_data(bool *touch_detected, uint16_t *x, uint16_t *y)
{
    stmpe811_clear_irq(&stmpe811_1_obj);

    /* Flip x and y according to landscape configuration */
    if (!stmpe811_get_data(&stmpe811_1_obj, touch_detected, y, x, true))
        return false;

    *x = (1 << 12) - 1 - *x;
    *y = (1 << 12) - 1 - *y;

    return true;
}

//------------------------------------------------------------------------------
