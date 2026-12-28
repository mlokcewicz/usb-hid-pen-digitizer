//------------------------------------------------------------------------------

/// @file exti.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "exti.h"

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

struct exti_context 
{
    exti_line_cb callbacks[EXTI_LINE15 + 1];
    IRQn_Type irqn[EXTI_LINE15 + 1];
};

//------------------------------------------------------------------------------

static struct exti_context ctx =
{
    .irqn = (IRQn_Type[EXTI_LINE15 + 1])
    {
        [EXTI_LINE0] = EXTI0_IRQn,
        [EXTI_LINE1] = EXTI1_IRQn,
        [EXTI_LINE2] = EXTI2_IRQn,
        [EXTI_LINE3] = EXTI3_IRQn,
        [EXTI_LINE4] = EXTI4_IRQn,
        [EXTI_LINE5] = EXTI9_5_IRQn,
        [EXTI_LINE6] = EXTI9_5_IRQn,
        [EXTI_LINE7] = EXTI9_5_IRQn,
        [EXTI_LINE8] = EXTI9_5_IRQn,
        [EXTI_LINE9] = EXTI9_5_IRQn,
        [EXTI_LINE10] = EXTI15_10_IRQn,
        [EXTI_LINE11] = EXTI15_10_IRQn,
        [EXTI_LINE12] = EXTI15_10_IRQn,
        [EXTI_LINE13] = EXTI15_10_IRQn,
        [EXTI_LINE14] = EXTI15_10_IRQn,
        [EXTI_LINE15] = EXTI15_10_IRQn,
    },
};

//------------------------------------------------------------------------------

void irq_handler(enum exti_line line)
{
    if (EXTI->PR & (1 << line))
    {
        EXTI->PR = 1 << line;

        if (ctx.callbacks[line])
            ctx.callbacks[line]();
    }
}

//------------------------------------------------------------------------------

bool exti_config(struct exti_cfg *cfg)
{
    if (!cfg || cfg->line > EXTI_LINE15 || cfg->port > EXTI_PORT_I)
        return false;

    if (cfg->line_cb)
        ctx.callbacks[cfg->line] = cfg->line_cb;

    uint8_t exti_group = cfg->line / 4; 
    uint8_t exti_offset = (cfg->line % 4) * 4;

    SYSCFG->EXTICR[exti_group] = (SYSCFG->EXTICR[exti_group] & ~(0x0F << exti_offset)) | (cfg->port << exti_offset);

    /* Unmask / mask interrupt */
    EXTI->IMR = (EXTI->IMR & ~(1 << cfg->line)) | (!!cfg->enable << cfg->line);

    /* Rising edge trigger */
    EXTI->RTSR = (EXTI->RTSR & ~(1 << cfg->line)) | (!!cfg->rising_edge << cfg->line);
    
    /* Falling edge trigger */
    EXTI->FTSR = (EXTI->FTSR & ~(1 << cfg->line)) | (!!cfg->falling_edge << cfg->line);

    if (cfg->enable)
    {
        NVIC_ClearPendingIRQ(ctx.irqn[cfg->line]);
        NVIC_SetPriority(ctx.irqn[cfg->line], NVIC_EncodePriority(NVIC_GetPriorityGrouping(), cfg->irq_priority, 0));
        NVIC_EnableIRQ(ctx.irqn[cfg->line]);
    }
    else
    {
        NVIC_DisableIRQ(ctx.irqn[cfg->line]);
    }

    return true;
}

//------------------------------------------------------------------------------

void EXTI0_IRQHandler(void)
{
    irq_handler(EXTI_LINE0);
} 

void EXTI1_IRQHandler(void) 
{
    irq_handler(EXTI_LINE1);
}

void EXTI2_IRQHandler(void) 
{
    irq_handler(EXTI_LINE2);
}

void EXTI3_IRQHandler(void) 
{
    irq_handler(EXTI_LINE3);
}

void EXTI4_IRQHandler(void) 
{
    irq_handler(EXTI_LINE4);
}

void EXTI9_5_IRQHandler(void)
{
    irq_handler(EXTI_LINE5);
    irq_handler(EXTI_LINE6);
    irq_handler(EXTI_LINE7);
    irq_handler(EXTI_LINE8);
    irq_handler(EXTI_LINE9);
}

void EXTI15_10_IRQHandler(void)
{
    irq_handler(EXTI_LINE10);
    irq_handler(EXTI_LINE11);
    irq_handler(EXTI_LINE12);
    irq_handler(EXTI_LINE13);
    irq_handler(EXTI_LINE14);
    irq_handler(EXTI_LINE15);
}
