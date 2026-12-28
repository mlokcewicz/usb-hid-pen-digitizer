//------------------------------------------------------------------------------

/// @file pwr.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "pwr.h"

#include <stm32f4xx_hal.h>

//------------------------------------------------------------------------------

void pwr_init(enum pwr_voltage_scaling range, bool overdrive_mode)
{
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    (void)RCC->APB1ENR; /* Allow the peripheral clock to become active */

    PWR->CR = (PWR->CR & ~PWR_CR_VOS) | (range & PWR_CR_VOS);
    (void)PWR->CR;

    if (!overdrive_mode)
        return;

    PWR->CR |= PWR_CR_ODEN;
    while (!(PWR->CSR & PWR_CSR_ODRDY)) {}
    
    PWR->CR |= PWR_CR_ODSWEN;
    while (!(PWR->CSR & PWR_CSR_ODSWRDY)) {}
}

//------------------------------------------------------------------------------
