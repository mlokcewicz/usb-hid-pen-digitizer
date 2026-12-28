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

//------------------------------------------------------------------------------

/// @brief Initializes USB drivers and stack
/// @return true if initialized succesfully
bool usb_manager_init(void);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* USB_MANAGER_H_ */

//------------------------------------------------------------------------------
