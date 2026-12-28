//------------------------------------------------------------------------------

/// @file usb_device.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef USB_DEVICE_H_
#define USB_DEVICE_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>

//------------------------------------------------------------------------------

/// @brief Initializes USB drivers and stack
/// @return true if initialized succesfully
bool usb_device_init(void);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* USB_DEVICE_H_ */

//------------------------------------------------------------------------------
