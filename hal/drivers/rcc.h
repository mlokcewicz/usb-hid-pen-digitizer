//------------------------------------------------------------------------------

/// @file rcc.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef RCC_H_
#define RCC_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

#define RCC_PLLP_2 0
#define RCC_PLLP_4 1
#define RCC_PLLP_6 2
#define RCC_PLLP_8 3

#define RCC_PLLSAI_DIVR_2  0
#define RCC_PLLSAI_DIVR_4  1
#define RCC_PLLSAI_DIVR_8  2
#define RCC_PLLSAI_DIVR_16 3

//------------------------------------------------------------------------------

struct main_pll_config
{
    bool main_pll_on;
    uint8_t pllm;    
    uint16_t plln;
    uint8_t pllp;
    uint8_t pllq;
    uint32_t pllsrc;

    bool pll_sai_on;
    uint8_t pll_sai_r;
    uint8_t pll_sai_n;
    uint8_t pll_sai_div_r;
};

struct rcc_config
{
    bool lsi_on;
    bool hsi_on;
    bool hse_on;
    bool hse_bypass;
    uint32_t ahb_presc;
    uint32_t apb1_presc;
    uint32_t apb2_presc;
    uint8_t sysclk_source;

    struct main_pll_config pll;
};

//------------------------------------------------------------------------------

/// @brief Configures oscillators, PLL and system clocks
/// @param cfg clock configuration
/// @return true after clock configuration completes
bool rcc_init(struct rcc_config *cfg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* RCC_H_ */

//------------------------------------------------------------------------------
