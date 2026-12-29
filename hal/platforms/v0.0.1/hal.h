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

#define HAL_DISP_WIDTH  320
#define HAL_DISP_HEIGHT 240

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

/// @brief Sets current display buffer and argument to finish callback
/// @param buf_addr frame buffer pointer
/// @param reg_reloaded_arg buffer set finished callback argument
void hal_set_display_frame_buf(uint32_t buf_addr, void *reg_reloaded_arg);

/// @brief Gets actual touch coordinated
/// @param touch_detected true if touch is detected
/// @param x actual 12 bit x value
/// @param y actual 12 bit y value
/// @return true if x and y are valid, otherwise false
bool hal_get_touch_data(bool *touch_detected, uint16_t *x, uint16_t *y);

//------------------------------------------------------------------------------

#endif /* HAL_H_ */
