//------------------------------------------------------------------------------

/// @file ltdc.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef LTDC_H_
#define LTDC_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

typedef bool (*ltdc_io_init_cb)(void);
typedef void (*ltdc_register_reload_cb)(void *arg);

//------------------------------------------------------------------------------

enum ltdc_pixel_format
{
    LTDC_PF_ARGB8888 = 0,
    LTDC_PF_RGB888,
    LTDC_PF_RGB565,
    LTDC_PF_ARGB1555,
    LTDC_PF_ARGB4444,
    LTDC_PF_L8,
    LTDC_PF_AL44,
    LTDC_PF_AL88,
};

//------------------------------------------------------------------------------

struct ltdc_cfg
{
    uint32_t hsync_width;
    uint32_t vsync_height;
    uint32_t hbp;
    uint32_t vbp;
    uint32_t hfp;
    uint32_t vfp;
    uint32_t active_width;
    uint32_t active_height;
    uint32_t signal_width;
    uint32_t signal_height;

    uint32_t hsync_active_hi;
    uint32_t vsync_active_hi;
    uint32_t de_active_hi;
    uint32_t pixel_clock_inverted;

    enum ltdc_pixel_format pixel_format;
    uint32_t bpp;
    uint32_t frame_buffer_addr;

    ltdc_io_init_cb io_init;
    ltdc_register_reload_cb reg_reloaded;

    uint32_t irq_priority;
};

//------------------------------------------------------------------------------

/// @brief Initializes LTDC driver 
/// @param cfg driver configuration
/// @return true if initialized correctly, otherwise false
bool ltdc_init(struct ltdc_cfg *cfg); 

/// @brief Sets new frame buffer address
/// @note reg_leoded callback is called on reg reload, when provided
/// @param buf_addr frame buffer address 
/// @param reg_reloaded_arg pointer to reg_reloaaded_cb argument
void ltdc_set_frame_buf(uint32_t buf_addr, void *reg_reloaded_arg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* LTDC_H_ */

//------------------------------------------------------------------------------
