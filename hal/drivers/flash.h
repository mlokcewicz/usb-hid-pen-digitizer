//------------------------------------------------------------------------------

/// @file flash.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef FLASH_H_
#define FLASH_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdint.h>

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

/// @brief Sets Flash access latency
/// @param latency number of Flash wait states
void flash_set_latency(uint32_t latency);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* FLASH_H_ */

//------------------------------------------------------------------------------
