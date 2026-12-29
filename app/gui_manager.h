//------------------------------------------------------------------------------

/// @file gui_manager.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef GUI_MANAGER_H_
#define GUI_MANAGER_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

typedef void (*gui_manager_touch_detected_cb)(bool touch_detected, uint16_t x, uint16_t y, bool barrel_sw, bool eraser_sw);

//------------------------------------------------------------------------------

/// @brief Initializaes GUI Manager module
/// @param touch_det_cb touch detected callback
/// @return true if initialized correctly, otherwise false
bool gui_manager_init(gui_manager_touch_detected_cb touch_det_cb);

/// @brief GUI Manager module process funtcion
void gui_manager_process(void);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* GUI_MANAGER_H_ */

//------------------------------------------------------------------------------
