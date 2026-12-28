//------------------------------------------------------------------------------

/// @file dma2d.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "dma2d.h"

#include <stddef.h>

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

enum dma2d_mode 
{
    DMA2D_MODE_MEM_TO_MEM,
    DMA2D_MODE_MEM_TO_MEM_WITH_CONV,
    DMA2D_MODE_MEM_TO_MEM_WITH_CONV_AND_BLEND,
    DMA2D_MODE_REG_TO_MEM,
};

//------------------------------------------------------------------------------

struct dma2d_context
{
    dma2d_transfer_finished_cb finish_cb;
}; 

//------------------------------------------------------------------------------

static struct dma2d_context ctx;

//------------------------------------------------------------------------------

static uint32_t color_encode(enum dma2d_output_pixel_format pixel_format, uint8_t r, uint8_t g, uint8_t b, uint8_t alpha)
{
    switch (pixel_format)
    {
    case DMA2D_OUTPUT_PF_ARGB8888:
    case DMA2D_OUTPUT_PF_RGB888:
        return (alpha << 24) | (r << 16) | (g << 8) | b;
    case DMA2D_OUTPUT_PF_RGB565:
        return ((r & 0b11111) << 11) | ((g & 0b111111) << 5) | (b & 0b11111);
    case DMA2D_OUTPUT_PF_ARGB1555:
        return ((alpha & 0b1) << 15) | ((r & 0b11111) << 10) | ((g & 0b11111) << 5) | (b & 0b11111);
    case DMA2D_OUTPUT_PF_ARGB4444:
        return ((alpha & 0b1111) << 12) | ((r & 0b1111) << 8) | ((g & 0b1111) << 4) | (b & 0b1111);
    default:
        return 0;
    }
}

void dma2d_init(dma2d_transfer_finished_cb finish_cb, uint32_t irq_priority)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2DEN;
    (void)RCC->AHB1ENR;

    if (finish_cb)
    {
        ctx.finish_cb = finish_cb;
        NVIC_ClearPendingIRQ(DMA2D_IRQn);
        NVIC_SetPriority(DMA2D_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), irq_priority, 0));
        NVIC_EnableIRQ(DMA2D_IRQn);
    }
    else
    {
        ctx.finish_cb = NULL;
        NVIC_DisableIRQ(DMA2D_IRQn);
    }
}

bool dma2d_fill(struct dms2d_fill_cfg *cfg)
{
    DMA2D->CR = 0; // mode / irq / start transfer

    DMA2D->OPFCCR = cfg->pixel_format;
    DMA2D->OCOLR = color_encode(cfg->pixel_format, cfg->r, cfg->g, cfg->b, cfg->alha);

    // Pixel per line | Lines
    DMA2D->NLR = (cfg->pixels_per_line << DMA2D_NLR_PL_Pos) | (cfg->lines << DMA2D_NLR_NL_Pos);
    DMA2D->OMAR = (uint32_t)cfg->dst;
    DMA2D->OOR = cfg->dst_line_offset; 

    DMA2D->CR |= (DMA2D_MODE_REG_TO_MEM << DMA2D_CR_MODE_Pos) | DMA2D_CR_TCIE | DMA2D_CR_START;

    return true;
}

bool dma2d_copy(struct dms2d_copy_cfg *cfg)
{
    if (!cfg || !cfg->src || !cfg->dst)
        return false;

    DMA2D->CR = 0; // mode / irq / start transfer

    DMA2D->FGMAR = (uint32_t)cfg->src;
    DMA2D->FGPFCCR = cfg->pixel_format << DMA2D_FGPFCCR_CM_Pos;
    DMA2D->OMAR = (uint32_t)cfg->dst;

    // Pixel per line | Lines
    DMA2D->NLR = (cfg->pixels_per_line << DMA2D_NLR_PL_Pos) | (cfg->lines << DMA2D_NLR_NL_Pos);
    DMA2D->FGOR = cfg->src_line_offset;
    DMA2D->OOR = cfg->dst_line_offset; 

    DMA2D->CR |= (DMA2D_MODE_MEM_TO_MEM << DMA2D_CR_MODE_Pos) | DMA2D_CR_TCIE | DMA2D_CR_START;
    
    return true;
}

bool dma2d_blend(struct dms2d_blend_cfg *cfg)
{
    if (!cfg || !cfg->src || !cfg->dst)
        return false;

    DMA2D->CR = 0; // mode / irq / start transfer

    DMA2D->FGMAR = (uint32_t)cfg->src;
    DMA2D->FGPFCCR = cfg->src_pixel_format << DMA2D_FGPFCCR_CM_Pos;
    DMA2D->BGMAR = (uint32_t)cfg->dst;
    DMA2D->BGPFCCR = cfg->dst_pixel_format << DMA2D_BGPFCCR_CM_Pos;
    DMA2D->OMAR = (uint32_t)cfg->dst;
    DMA2D->OPFCCR = cfg->dst_pixel_format << DMA2D_OPFCCR_CM_Pos;

    DMA2D->FGPFCCR = (DMA2D->FGPFCCR & ~DMA2D_FGPFCCR_AM) | (!!cfg->overide_src_alpha << DMA2D_FGPFCCR_AM_Pos);

    if (cfg->overide_src_alpha)
        DMA2D->FGPFCCR = (DMA2D->FGPFCCR & ~DMA2D_FGPFCCR_ALPHA) | (cfg->src_alpha << DMA2D_FGPFCCR_ALPHA_Pos);

    // Pixel per line | Lines
    DMA2D->NLR = (cfg->pixels_per_line << DMA2D_NLR_PL_Pos) | (cfg->lines << DMA2D_NLR_NL_Pos);
    DMA2D->FGOR = cfg->src_line_offset;
    DMA2D->BGOR = cfg->dst_line_offset;
    DMA2D->OOR = cfg->dst_line_offset; 

    DMA2D->CR |= (DMA2D_MODE_MEM_TO_MEM_WITH_CONV_AND_BLEND << DMA2D_CR_MODE_Pos) | DMA2D_CR_TCIE | DMA2D_CR_START;

    return true;
}

//------------------------------------------------------------------------------

void DMA2D_IRQHandler(void)
{
    if (DMA2D->ISR & DMA2D_ISR_TCIF)
    {
        DMA2D->IFCR = DMA2D_IFCR_CTCIF;

        if (ctx.finish_cb)
            ctx.finish_cb();
    }
}

//------------------------------------------------------------------------------
