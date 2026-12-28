//------------------------------------------------------------------------------

/// @file rcc.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "rcc.h"

#include <stm32f4xx_hal.h>

//------------------------------------------------------------------------------

bool rcc_init(struct rcc_config *cfg)
{
    /* HSI on */
    RCC->CR |= 1 << RCC_CR_HSION_Pos;
    
    while (!(RCC->CR & RCC_CR_HSIRDY)) {};

    /* SYSCLK switch */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_HSI;

    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI) {}

    RCC->CR &= ~RCC_CR_PLLON;
    while (RCC->CR & RCC_CR_PLLRDY) {}

    /* LSI on / off */
    RCC->CSR &= ~RCC_CSR_LSION;
    RCC->CSR |= cfg->lsi_on << RCC_CSR_LSION_Pos;
    
    while (cfg->lsi_on && !(RCC->CSR & RCC_CSR_LSIRDY)) {};
 
    /* HSE on / off */
    RCC->CR &= ~RCC_CR_HSEON;
    while (RCC->CR & RCC_CR_HSERDY) {};

    RCC->CR &= ~RCC_CR_HSEBYP;
    RCC->CR |= (uint32_t)cfg->hse_bypass << RCC_CR_HSEBYP_Pos;

    RCC->CR |= cfg->hse_on << RCC_CR_HSEON_Pos;

    while (cfg->hse_on && !(RCC->CR & RCC_CR_HSERDY)) {};

    /* APHB prescaler */
    RCC->CFGR &= ~RCC_CFGR_HPRE;
    RCC->CFGR |= cfg->ahb_presc;

    /* APB1 prescaler */
    RCC->CFGR &= ~RCC_CFGR_PPRE1;
    RCC->CFGR |= cfg->apb1_presc;

    /* APB2 prescaler */
    RCC->CFGR &= ~RCC_CFGR_PPRE2;
    RCC->CFGR |= cfg->apb2_presc;

    if (cfg->pll.pll_sai_on)
    {
        RCC->PLLSAICFGR = 0;
        RCC->PLLSAICFGR |= cfg->pll.pll_sai_r << RCC_PLLSAICFGR_PLLSAIR_Pos;
        RCC->PLLSAICFGR |= cfg->pll.pll_sai_n << RCC_PLLSAICFGR_PLLSAIN_Pos;
        RCC->DCKCFGR |= cfg->pll.pll_sai_div_r << RCC_DCKCFGR_PLLSAIDIVR_Pos; 
    }

    /* PLLN */
    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLN;
    RCC->PLLCFGR |= cfg->pll.plln << RCC_PLLCFGR_PLLN_Pos;
    
    /* PLLM */
    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLM;
    RCC->PLLCFGR |= cfg->pll.pllm << RCC_PLLCFGR_PLLM_Pos;
    
    /* PLLP */
    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLP;
    RCC->PLLCFGR |= cfg->pll.pllp << RCC_PLLCFGR_PLLP_Pos;
    
    /* PLLQ */
    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLQ;
    RCC->PLLCFGR |= cfg->pll.pllq << RCC_PLLCFGR_PLLQ_Pos;

    /* PLLSRC */
    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLSRC;
    RCC->PLLCFGR |= cfg->pll.pllsrc;
    
    RCC->CR |= cfg->pll.main_pll_on << RCC_CR_PLLON_Pos;

    while (cfg->pll.main_pll_on && !(RCC->CR & RCC_CR_PLLRDY)) {};

    /* SYSCLK switch */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= cfg->sysclk_source;

    while ((RCC->CFGR & RCC_CFGR_SWS) != ((uint32_t)cfg->sysclk_source << RCC_CFGR_SWS_Pos)) {}

    /* HSI on / off */
    RCC->CR &= ~RCC_CR_HSION;
    RCC->CR |= cfg->hsi_on << RCC_CR_HSION_Pos;
    
    while (cfg->hsi_on && !(RCC->CR & RCC_CR_HSIRDY)) {};

    if (cfg->pll.pll_sai_on)
    {
        RCC->CR |= RCC_CR_PLLSAION;
        while (!(RCC->CR & RCC_CR_PLLSAIRDY)) {};
    }
  
    return true;
}

//------------------------------------------------------------------------------
