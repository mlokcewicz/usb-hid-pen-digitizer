//------------------------------------------------------------------------------

/// @file usb_manager.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef USB_MANAGER_H_
#define USB_MANAGER_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

/// @brief Initializes USB drivers and stack
/// @return true if initialized succesfully
bool usb_manager_init(void);

/// @brief Sends USB custom HID report
/// @param report report pointer
/// @return true if sent correctly, otherwise false

/// @brief Sends position over USB custom HID report
/// @param touch_detected touch detected state 
/// @param x x position [12 bits]
/// @param y y position [12 bits]
/// @param barrel_sw barrel switch state
/// @param eraser_sw eraser switch state
/// @return true if sent correctly, otherwise false
bool usb_manager_send_pos(bool touch_detected, uint16_t x, uint16_t y, bool barrel_sw, bool eraser_sw);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* USB_MANAGER_H_ */

//------------------------------------------------------------------------------
