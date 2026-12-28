//------------------------------------------------------------------------------

/// @file ltdc.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "ltdc.h"

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

struct ltdc_context 
{
    ltdc_register_reload_cb reg_reloaded_cb;
    void *reg_reloaded_arg;
};

//------------------------------------------------------------------------------

static struct ltdc_context ctx;

//------------------------------------------------------------------------------

bool ltdc_init(struct ltdc_cfg *cfg)
{
    if (!cfg)
        return false;

    if (cfg->io_init && !cfg->io_init())
        return false;

    ctx.reg_reloaded_cb = cfg->reg_reloaded;

    if (ctx.reg_reloaded_cb)
    {
        NVIC_ClearPendingIRQ(LTDC_IRQn);
        NVIC_SetPriority(LTDC_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), cfg->irq_priority, 0));
        NVIC_EnableIRQ(LTDC_IRQn);
    }
    else
    {
        NVIC_DisableIRQ(LTDC_IRQn);
    }

    /* LTDC clock enable */
    RCC->APB2ENR |= RCC_APB2ENR_LTDCEN;
    (void)RCC->APB2ENR;

    LTDC->SSCR = 0;
    LTDC->SSCR = ((cfg->hsync_width - 1) << LTDC_SSCR_HSW_Pos) | ((cfg->vsync_height - 1) << LTDC_SSCR_VSH_Pos); // HSYNC_Width -1, VSYNC_Width -1 
    LTDC->BPCR = 0;
    LTDC->BPCR = ((cfg->hsync_width + cfg->hbp - 1) << LTDC_BPCR_AHBP_Pos) | ((cfg->vsync_height + cfg->vbp - 1) << LTDC_BPCR_AVBP_Pos); // Bakck porch, HSYNC_Width + HBP -1, VSYNC_Width + VBP - 1
    LTDC->AWCR = 0;
    LTDC->AWCR = ((cfg->hsync_width + cfg->hbp + cfg->active_width - 1) << LTDC_AWCR_AAW_Pos) | ((cfg->vsync_height + cfg->vbp + cfg->active_height - 1) << LTDC_AWCR_AAH_Pos); // Active Height and Width, HSYNC_Width + HBP + Active_width - 1, VSYNC_Width + VFB + Active Height - 1 max 1024 x 768
    LTDC->TWCR = 0;  
    LTDC->TWCR = ((cfg->hsync_width + cfg->hbp + cfg->active_width + cfg->hfp - 1) << LTDC_TWCR_TOTALW_Pos) | ((cfg->vsync_height + cfg->vbp + cfg->active_height + cfg->vfp - 1) << LTDC_TWCR_TOTALH_Pos); // Total width HSYNC_Width + HBP + ACtive_width + HFP - 1 
    
    LTDC->GCR = 0x00002220; 
    LTDC->GCR = (cfg->hsync_active_hi << LTDC_GCR_HSPOL_Pos) | (cfg->vsync_active_hi << LTDC_GCR_VSPOL_Pos) | (cfg->de_active_hi << LTDC_GCR_DEPOL_Pos) | (cfg->pixel_clock_inverted << LTDC_GCR_PCPOL_Pos); // configuration - HSYNC, VSYNC, DE Pixel clock out polarity, dithering off
    
    LTDC->BCCR = LTDC_BCCR_BCRED_Msk; // Constant bacground

    // Layers and windows
    LTDC_Layer1->WHPCR = (cfg->hsync_width + cfg->hbp + cfg->active_width - 1) << LTDC_LxWHPCR_WHSPPOS_Pos | (cfg->hsync_width + cfg->hbp) << LTDC_LxWHPCR_WHSTPOS_Pos;
    LTDC_Layer1->WVPCR = (cfg->vsync_height + cfg->vbp + cfg->active_height - 1) << LTDC_LxWVPCR_WVSPPOS_Pos | (cfg->vsync_height + cfg->vbp) << LTDC_LxWVPCR_WVSTPOS_Pos;

    // Pixel format
    LTDC_Layer1->PFCR = cfg->pixel_format; // RGB888
    
    // Frame buffer 
    LTDC_Layer1->CFBAR = cfg->frame_buffer_addr; // Address
    LTDC_Layer1->CFBLR = (cfg->active_width * cfg->bpp) << LTDC_LxCFBLR_CFBP_Pos | (cfg->active_width * cfg->bpp + 3) << LTDC_LxCFBLR_CFBLL_Pos; // Line length, pitch
    LTDC_Layer1->CFBLNR = cfg->active_height; // Lines number 

    // Blending BC = BF1 * C + BF2 * Cs
    // C - current layer color (Layer 1)
    // Cs - subjacent layer color (background)
    // BF1 - constant alpha (CACR) or Pixel alpha x constant alpha
    // BF2 - 1 - constant alpha or 1 - (pixel alpha * constant alpha)
    LTDC_Layer1->CACR = 0xFF; // 0xFF is 100% for Layer 1 color
    LTDC_Layer1->BFCR = (0b110 << LTDC_LxBFCR_BF1_Pos) | (0b111 << LTDC_LxBFCR_BF2_Pos); // Blending factors 
    LTDC_Layer1->DCCR = 0x00000000; // Default color outside the window - transparent black
    
    // Color keying
    LTDC_Layer1->CKCR = 0xFF << LTDC_LxCKCR_CKBLUE_Pos; // set to 0

    /* Enable layer with color keying */
    // LTDC_Layer1->CR |= LTDC_LxCR_LEN | LTDC_LxCR_COLKEN;
    
    /* Enable layer */
    LTDC_Layer1->CR |= LTDC_LxCR_LEN;
    
    /* Reload registers */
    LTDC->SRCR |= (LTDC_SRCR_IMR | LTDC_SRCR_VBR);

    /* Enable LTDC */
    LTDC->GCR |= LTDC_GCR_LTDCEN;

    return true;
}

void ltdc_set_frame_buf(uint32_t buf_addr, void *reg_reloaded_arg)
{
    ctx.reg_reloaded_arg = reg_reloaded_arg;

    LTDC->ICR = LTDC_ICR_CRRIF;
    LTDC->IER |= LTDC_IER_RRIE;

    LTDC_Layer1->CFBAR = buf_addr; // Address

    LTDC->SRCR |= LTDC_SRCR_VBR;
}

//------------------------------------------------------------------------------

void LTDC_IRQHandler(void)
{
    if (LTDC->ISR & LTDC_ISR_RRIF)
    {
        LTDC->IER &= ~LTDC_IER_RRIE;

        if (ctx.reg_reloaded_cb)
            ctx.reg_reloaded_cb(ctx.reg_reloaded_arg);

        LTDC->ICR = LTDC_ICR_CRRIF;
    }
}

void LTDC_ER_IRQHandler(void)
{

}

//------------------------------------------------------------------------------
