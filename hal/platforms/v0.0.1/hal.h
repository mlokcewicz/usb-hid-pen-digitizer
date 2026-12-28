//------------------------------------------------------------------------------

/// @file hal.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef HAL_H_
#define HAL_H_

//------------------------------------------------------------------------------

#include <stdbool.h>

//------------------------------------------------------------------------------

/// @brief Initializes platform hardware
/// @return true if initialized correctly 
bool hal_init(void);

/// @brief Toggles LED
void hal_led_toggle(void);

//------------------------------------------------------------------------------

#endif /* HAL_H_ */
