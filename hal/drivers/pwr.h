//------------------------------------------------------------------------------

/// @file pwr.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef PWR_H_
#define PWR_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

enum pwr_voltage_scaling
{
    PWR_VOLTAGE_SCALING_RANGE1 = PWR_CR_VOS_1 | PWR_CR_VOS_0,
    PWR_VOLTAGE_SCALING_RANGE2 = PWR_CR_VOS_1,
    PWR_VOLTAGE_SCALING_RANGE3 = PWR_CR_VOS_0,
};

//------------------------------------------------------------------------------

/// @brief Sets the regulator voltage scale and overdirve mode
/// @param range regulator voltage scaling range
void pwr_init(enum pwr_voltage_scaling range, bool overdrive_mode);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* PWR_H_ */

//------------------------------------------------------------------------------
