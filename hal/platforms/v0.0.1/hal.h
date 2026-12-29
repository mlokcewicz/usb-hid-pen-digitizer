//------------------------------------------------------------------------------

/// @file hal.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef HAL_H_
#define HAL_H_

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

//------------------------------------------------------------------------------

/// @brief Initializes platform hardware
/// @return true if initialized correctly 
bool hal_init(void);

/// @brief Toggles LED
void hal_led_toggle(void);

/// @brief Returns display buffer pointer
/// @param idx buffer index
/// @return buffer pointer or NULL
uint8_t *hal_get_display_buf(uint8_t idx);

/// @brief Returns display buffer size
/// @param idx buffer index
/// @return buffer size or 0
size_t hal_get_display_buf_size(uint8_t idx);

//------------------------------------------------------------------------------

#endif /* HAL_H_ */
