//------------------------------------------------------------------------------

/// @file dma.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "dma.h"

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

enum dma_isr_status
{
    DMA_ISR_FIFO_ERR = 1 << 0,
    DMA_ISR_DIRECT_MODE_ERR = 1 << 2,
    DMA_ISR_TRANSFER_ERR = 1 << 3,
    DMA_ISR_HT = 1 << 4,
    DMA_ISR_TC = 1 << 5,
};

//------------------------------------------------------------------------------

struct dma_context
{
    DMA_Stream_TypeDef *stream_base;
    dma_tc_cb tc;
    dma_ht_cb ht;
    dma_transfer_error_cb transfer_error;
    dma_fifo_error_cb fifo_error;
    dma_direct_mode_error_cb direct_mode_error;
};

//------------------------------------------------------------------------------

static struct dma_context ctx[2][8] =
{
    [DMA_INSTANCE_1] =
    {
        [DMA_STREAM_0] = {.stream_base = DMA1_Stream0},
        [DMA_STREAM_1] = {.stream_base = DMA1_Stream1},
        [DMA_STREAM_2] = {.stream_base = DMA1_Stream2},
        [DMA_STREAM_3] = {.stream_base = DMA1_Stream3},
        [DMA_STREAM_4] = {.stream_base = DMA1_Stream4},
        [DMA_STREAM_5] = {.stream_base = DMA1_Stream5},
        [DMA_STREAM_6] = {.stream_base = DMA1_Stream6},
        [DMA_STREAM_7] = {.stream_base = DMA1_Stream7},
    },
    [DMA_INSTANCE_2] =
    {
        [DMA_STREAM_0] = {.stream_base = DMA2_Stream0},
        [DMA_STREAM_1] = {.stream_base = DMA2_Stream1},
        [DMA_STREAM_2] = {.stream_base = DMA2_Stream2},
        [DMA_STREAM_3] = {.stream_base = DMA2_Stream3},
        [DMA_STREAM_4] = {.stream_base = DMA2_Stream4},
        [DMA_STREAM_5] = {.stream_base = DMA2_Stream5},
        [DMA_STREAM_6] = {.stream_base = DMA2_Stream6},
        [DMA_STREAM_7] = {.stream_base = DMA2_Stream7},
    },
};

//------------------------------------------------------------------------------

static void dma_irq_handler(enum dma_instance inst, enum dma_stream stream, enum dma_isr_status isr_status)
{
    struct dma_context *context = &ctx[inst][stream];

    if ((isr_status & DMA_ISR_FIFO_ERR) && context->fifo_error)
            context->fifo_error();

    if ((isr_status & DMA_ISR_DIRECT_MODE_ERR) && context->direct_mode_error)
            context->direct_mode_error();

    if ((isr_status & DMA_ISR_TRANSFER_ERR) && context->transfer_error)
            context->transfer_error();

    if ((isr_status & DMA_ISR_HT) && context->ht)
            context->ht();

    if ((isr_status & DMA_ISR_TC) && context->tc)
            context->tc();
}

//------------------------------------------------------------------------------

void dma_init(enum dma_instance inst)
{
    RCC->AHB1ENR |= inst == DMA_INSTANCE_1 ? RCC_AHB1ENR_DMA1EN : RCC_AHB1ENR_DMA2EN;
    (void)RCC->AHB1ENR;
}

bool dma_stream_config(const struct dma_stream_cfg *cfg)
{
    if (!cfg || (uint32_t)cfg->inst > DMA_INSTANCE_2 || (uint32_t)cfg->stream > DMA_STREAM_7 ||
        (uint32_t)cfg->memory_size > DMA_DATA_SIZE_32_BIT ||
        (uint32_t)cfg->peripheral_size > DMA_DATA_SIZE_32_BIT || (uint32_t)cfg->direction > DMA_MEMORY_TO_PERIPHERAL ||
        (uint32_t)cfg->priority > DMA_PRIORITY_VERY_HIGH || cfg->irq_priority >= (1UL << __NVIC_PRIO_BITS) ||
        cfg->count == 0 || cfg->count > 65535 ||
        !cfg->peripheral_address || !cfg->memory_address_0 || (!cfg->memory_address_1 && cfg->double_buffer))
        return false;

    struct dma_context *context = &ctx[cfg->inst][cfg->stream];
    DMA_Stream_TypeDef *base = context->stream_base;
    
    base->CR &= ~DMA_SxCR_EN;
    while (base->CR & DMA_SxCR_EN) {}; /* Wait for stream ready to be configured */

    context->tc = cfg->tc;
    context->ht = cfg->ht;
    context->transfer_error = cfg->transfer_error;
    context->direct_mode_error = cfg->direct_mode_error;
    context->fifo_error = cfg->fifo_error;

    base->CR = 0;
    base->FCR = 0;

    base->PAR = cfg->peripheral_address;
    base->M0AR = cfg->memory_address_0;
    base->M1AR = cfg->memory_address_1;
    base->NDTR = cfg->count;
    base->FCR |= (cfg->direct_mode_disable << DMA_SxFCR_DMDIS_Pos) | (cfg->fifo_thr << DMA_SxFCR_FTH_Pos);
    base->CR = ((uint32_t)cfg->memory_burst << DMA_SxCR_MBURST_Pos) |
                ((uint32_t)cfg->periph_burst << DMA_SxCR_PBURST_Pos) |
                ((uint32_t)cfg->double_buffer << DMA_SxCR_DBM_Pos) |
                ((uint32_t)cfg->channel << DMA_SxCR_CHSEL_Pos) |
                ((uint32_t)cfg->priority << DMA_SxCR_PL_Pos) |
                ((uint32_t)cfg->periph_inc_offset << DMA_SxCR_PINCOS_Pos) |
                ((uint32_t)cfg->memory_size << DMA_SxCR_MSIZE_Pos) |
                ((uint32_t)cfg->peripheral_size << DMA_SxCR_PSIZE_Pos) |
                ((uint32_t)cfg->memory_increment << DMA_SxCR_MINC_Pos) |
                ((uint32_t)cfg->peripheral_increment << DMA_SxCR_PINC_Pos) |
                ((uint32_t)cfg->circular << DMA_SxCR_CIRC_Pos) |
                ((uint32_t)cfg->direction << DMA_SxCR_DIR_Pos) |
                ((uint32_t)cfg->peripheral_flow_ctrl << DMA_SxCR_PFCTRL_Pos);
                
    const IRQn_Type irq[][8] =
    {
        [DMA_INSTANCE_1] =
        {
            [DMA_STREAM_0] = DMA1_Stream0_IRQn,
            [DMA_STREAM_1] = DMA1_Stream1_IRQn,
            [DMA_STREAM_2] = DMA1_Stream2_IRQn,
            [DMA_STREAM_3] = DMA1_Stream3_IRQn,
            [DMA_STREAM_4] = DMA1_Stream4_IRQn,
            [DMA_STREAM_5] = DMA1_Stream5_IRQn,
            [DMA_STREAM_6] = DMA1_Stream6_IRQn,
            [DMA_STREAM_7] = DMA1_Stream7_IRQn,
        },
        [DMA_INSTANCE_2] =
        {
            [DMA_STREAM_0] = DMA2_Stream0_IRQn,
            [DMA_STREAM_1] = DMA2_Stream1_IRQn,
            [DMA_STREAM_2] = DMA2_Stream2_IRQn,
            [DMA_STREAM_3] = DMA2_Stream3_IRQn,
            [DMA_STREAM_4] = DMA2_Stream4_IRQn,
            [DMA_STREAM_5] = DMA2_Stream5_IRQn,
            [DMA_STREAM_6] = DMA2_Stream6_IRQn,
            [DMA_STREAM_7] = DMA2_Stream7_IRQn,
        },
    };

    uint32_t flags_offset[] =
    {
        [DMA_STREAM_0] = DMA_LISR_FEIF0_Pos,
        [DMA_STREAM_1] = DMA_LISR_FEIF1_Pos,
        [DMA_STREAM_2] = DMA_LISR_FEIF2_Pos,
        [DMA_STREAM_3] = DMA_LISR_FEIF3_Pos,
        [DMA_STREAM_4] = DMA_HISR_FEIF4_Pos,
        [DMA_STREAM_5] = DMA_HISR_FEIF5_Pos,
        [DMA_STREAM_6] = DMA_HISR_FEIF6_Pos,
        [DMA_STREAM_7] = DMA_HISR_FEIF7_Pos,
    };

    NVIC_DisableIRQ(irq[cfg->inst][cfg->stream]);
    NVIC_SetPriority(irq[cfg->inst][cfg->stream], NVIC_EncodePriority(NVIC_GetPriorityGrouping(), cfg->irq_priority, 0));

    DMA_TypeDef *dma_base = cfg->inst == DMA_INSTANCE_1 ? DMA1 : DMA2;

    if (cfg->stream > 3) dma_base->HIFCR = (0b111101 << flags_offset[cfg->stream]);
    else dma_base->LIFCR = (0b111101 << flags_offset[cfg->stream]);

    if (context->tc)
    {
        base->CR |= DMA_SxCR_TCIE;
        NVIC_EnableIRQ(irq[cfg->inst][cfg->stream]);
    }
    if (context->ht)
    {
        base->CR |= DMA_SxCR_HTIE;
        NVIC_EnableIRQ(irq[cfg->inst][cfg->stream]);
    }
    if (context->transfer_error)
    {
        base->CR |= DMA_SxCR_TEIE;
        NVIC_EnableIRQ(irq[cfg->inst][cfg->stream]);
    }
    if (context->direct_mode_error)
    {
        base->CR |= DMA_SxCR_DMEIE;
        NVIC_EnableIRQ(irq[cfg->inst][cfg->stream]);
    }
    if (context->fifo_error)
    {
        base->FCR |= DMA_SxFCR_FEIE;
        NVIC_EnableIRQ(irq[cfg->inst][cfg->stream]);
    }

    return true;
}

bool dma_stream_enable(enum dma_instance inst, enum dma_stream stream, bool enable)
{
    if ((uint32_t)inst > DMA_INSTANCE_2 || (uint32_t)stream > DMA_STREAM_7)
        return false;

    DMA_Stream_TypeDef *base = ctx[inst][stream].stream_base;

    base->CR &= ~DMA_SxCR_EN;
    base->CR |= (uint32_t)enable << DMA_SxCR_EN_Pos;

    return true;
}

//------------------------------------------------------------------------------

void DMA1_Stream0_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->LISR & DMA_LISR_FEIF0);
    isr_status |= !!(DMA1->LISR & DMA_LISR_DMEIF0) << 2;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TEIF0) << 3;
    isr_status |= !!(DMA1->LISR & DMA_LISR_HTIF0) << 4;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TCIF0) << 5;

    DMA1->LIFCR = DMA_LIFCR_CFEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CTEIF0 | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTCIF0;
    
    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_0, isr_status);
}

void DMA1_Stream1_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->LISR & DMA_LISR_FEIF1);
    isr_status |= !!(DMA1->LISR & DMA_LISR_DMEIF1) << 2;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TEIF1) << 3;
    isr_status |= !!(DMA1->LISR & DMA_LISR_HTIF1) << 4;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TCIF1) << 5;

    DMA1->LIFCR = DMA_LIFCR_CFEIF1 | DMA_LIFCR_CDMEIF1 | DMA_LIFCR_CTEIF1 | DMA_LIFCR_CHTIF1 | DMA_LIFCR_CTCIF1;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_1, isr_status);
}

void DMA1_Stream2_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->LISR & DMA_LISR_FEIF2);
    isr_status |= !!(DMA1->LISR & DMA_LISR_DMEIF2) << 2;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TEIF2) << 3;
    isr_status |= !!(DMA1->LISR & DMA_LISR_HTIF2) << 4;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TCIF2) << 5;

    DMA1->LIFCR = DMA_LIFCR_CFEIF2 | DMA_LIFCR_CDMEIF2 | DMA_LIFCR_CTEIF2 | DMA_LIFCR_CHTIF2 | DMA_LIFCR_CTCIF2;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_2, isr_status);
}

void DMA1_Stream3_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->LISR & DMA_LISR_FEIF3);
    isr_status |= !!(DMA1->LISR & DMA_LISR_DMEIF3) << 2;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TEIF3) << 3;
    isr_status |= !!(DMA1->LISR & DMA_LISR_HTIF3) << 4;
    isr_status |= !!(DMA1->LISR & DMA_LISR_TCIF3) << 5;

    DMA1->LIFCR = DMA_LIFCR_CFEIF3 | DMA_LIFCR_CDMEIF3 | DMA_LIFCR_CTEIF3 | DMA_LIFCR_CHTIF3 | DMA_LIFCR_CTCIF3;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_3, isr_status);
}

void DMA1_Stream4_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->HISR & DMA_HISR_FEIF4);
    isr_status |= !!(DMA1->HISR & DMA_HISR_DMEIF4) << 2;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TEIF4) << 3;
    isr_status |= !!(DMA1->HISR & DMA_HISR_HTIF4) << 4;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TCIF4) << 5;

    DMA1->HIFCR = DMA_HIFCR_CFEIF4 | DMA_HIFCR_CDMEIF4 | DMA_HIFCR_CTEIF4 | DMA_HIFCR_CHTIF4 | DMA_HIFCR_CTCIF4;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_4, isr_status);
}

void DMA1_Stream5_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->HISR & DMA_HISR_FEIF5);
    isr_status |= !!(DMA1->HISR & DMA_HISR_DMEIF5) << 2;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TEIF5) << 3;
    isr_status |= !!(DMA1->HISR & DMA_HISR_HTIF5) << 4;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TCIF5) << 5;

    DMA1->HIFCR = DMA_HIFCR_CFEIF5 | DMA_HIFCR_CDMEIF5 | DMA_HIFCR_CTEIF5 | DMA_HIFCR_CHTIF5 | DMA_HIFCR_CTCIF5;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_5, isr_status);
}

void DMA1_Stream6_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->HISR & DMA_HISR_FEIF6);
    isr_status |= !!(DMA1->HISR & DMA_HISR_DMEIF6) << 2;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TEIF6) << 3;
    isr_status |= !!(DMA1->HISR & DMA_HISR_HTIF6) << 4;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TCIF6) << 5;

    DMA1->HIFCR = DMA_HIFCR_CFEIF6 | DMA_HIFCR_CDMEIF6 | DMA_HIFCR_CTEIF6 | DMA_HIFCR_CHTIF6 | DMA_HIFCR_CTCIF6;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_6, isr_status);
}

void DMA1_Stream7_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA1->HISR & DMA_HISR_FEIF7);
    isr_status |= !!(DMA1->HISR & DMA_HISR_DMEIF7) << 2;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TEIF7) << 3;
    isr_status |= !!(DMA1->HISR & DMA_HISR_HTIF7) << 4;
    isr_status |= !!(DMA1->HISR & DMA_HISR_TCIF7) << 5;

    DMA1->HIFCR = DMA_HIFCR_CFEIF7 | DMA_HIFCR_CDMEIF7 | DMA_HIFCR_CTEIF7 | DMA_HIFCR_CHTIF7 | DMA_HIFCR_CTCIF7;

    dma_irq_handler(DMA_INSTANCE_1, DMA_STREAM_7, isr_status);
}

void DMA2_Stream0_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->LISR & DMA_LISR_FEIF0);
    isr_status |= !!(DMA2->LISR & DMA_LISR_DMEIF0) << 2;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TEIF0) << 3;
    isr_status |= !!(DMA2->LISR & DMA_LISR_HTIF0) << 4;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TCIF0) << 5;

    DMA2->LIFCR = DMA_LIFCR_CFEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CTEIF0 | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTCIF0;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_0, isr_status);
}

void DMA2_Stream1_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->LISR & DMA_LISR_FEIF1);
    isr_status |= !!(DMA2->LISR & DMA_LISR_DMEIF1) << 2;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TEIF1) << 3;
    isr_status |= !!(DMA2->LISR & DMA_LISR_HTIF1) << 4;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TCIF1) << 5;

    DMA2->LIFCR = DMA_LIFCR_CFEIF1 | DMA_LIFCR_CDMEIF1 | DMA_LIFCR_CTEIF1 | DMA_LIFCR_CHTIF1 | DMA_LIFCR_CTCIF1;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_1, isr_status);
}

void DMA2_Stream2_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->LISR & DMA_LISR_FEIF2);
    isr_status |= !!(DMA2->LISR & DMA_LISR_DMEIF2) << 2;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TEIF2) << 3;
    isr_status |= !!(DMA2->LISR & DMA_LISR_HTIF2) << 4;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TCIF2) << 5;

    DMA2->LIFCR = DMA_LIFCR_CFEIF2 | DMA_LIFCR_CDMEIF2 | DMA_LIFCR_CTEIF2 | DMA_LIFCR_CHTIF2 | DMA_LIFCR_CTCIF2;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_2, isr_status);
}

void DMA2_Stream3_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->LISR & DMA_LISR_FEIF3);
    isr_status |= !!(DMA2->LISR & DMA_LISR_DMEIF3) << 2;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TEIF3) << 3;
    isr_status |= !!(DMA2->LISR & DMA_LISR_HTIF3) << 4;
    isr_status |= !!(DMA2->LISR & DMA_LISR_TCIF3) << 5;

    DMA2->LIFCR = DMA_LIFCR_CFEIF3 | DMA_LIFCR_CDMEIF3 | DMA_LIFCR_CTEIF3 | DMA_LIFCR_CHTIF3 | DMA_LIFCR_CTCIF3;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_3, isr_status);
}

void DMA2_Stream4_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->HISR & DMA_HISR_FEIF4);
    isr_status |= !!(DMA2->HISR & DMA_HISR_DMEIF4) << 2;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TEIF4) << 3;
    isr_status |= !!(DMA2->HISR & DMA_HISR_HTIF4) << 4;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TCIF4) << 5;

    DMA2->HIFCR = DMA_HIFCR_CFEIF4 | DMA_HIFCR_CDMEIF4 | DMA_HIFCR_CTEIF4 | DMA_HIFCR_CHTIF4 | DMA_HIFCR_CTCIF4;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_4, isr_status);
}

void DMA2_Stream5_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->HISR & DMA_HISR_FEIF5);
    isr_status |= !!(DMA2->HISR & DMA_HISR_DMEIF5) << 2;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TEIF5) << 3;
    isr_status |= !!(DMA2->HISR & DMA_HISR_HTIF5) << 4;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TCIF5) << 5;

    DMA2->HIFCR = DMA_HIFCR_CFEIF5 | DMA_HIFCR_CDMEIF5 | DMA_HIFCR_CTEIF5 | DMA_HIFCR_CHTIF5 | DMA_HIFCR_CTCIF5;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_5, isr_status);
}

void DMA2_Stream6_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->HISR & DMA_HISR_FEIF6);
    isr_status |= !!(DMA2->HISR & DMA_HISR_DMEIF6) << 2;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TEIF6) << 3;
    isr_status |= !!(DMA2->HISR & DMA_HISR_HTIF6) << 4;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TCIF6) << 5;

    DMA2->HIFCR = DMA_HIFCR_CFEIF6 | DMA_HIFCR_CDMEIF6 | DMA_HIFCR_CTEIF6 | DMA_HIFCR_CHTIF6 | DMA_HIFCR_CTCIF6;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_6, isr_status);
}

void DMA2_Stream7_IRQHandler(void)
{
    enum dma_isr_status isr_status = 0;
    isr_status |= !!(DMA2->HISR & DMA_HISR_FEIF7);
    isr_status |= !!(DMA2->HISR & DMA_HISR_DMEIF7) << 2;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TEIF7) << 3;
    isr_status |= !!(DMA2->HISR & DMA_HISR_HTIF7) << 4;
    isr_status |= !!(DMA2->HISR & DMA_HISR_TCIF7) << 5;

    DMA2->HIFCR = DMA_HIFCR_CFEIF7 | DMA_HIFCR_CDMEIF7 | DMA_HIFCR_CTEIF7 | DMA_HIFCR_CHTIF7 | DMA_HIFCR_CTCIF7;

    dma_irq_handler(DMA_INSTANCE_2, DMA_STREAM_7, isr_status);
}
