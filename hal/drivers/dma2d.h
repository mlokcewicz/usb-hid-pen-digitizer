//------------------------------------------------------------------------------

/// @file dma2d.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef DMA2D_H_
#define DMA2D_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

typedef void (*dma2d_transfer_finished_cb)(void);

//------------------------------------------------------------------------------

enum dma2d_input_pixel_format
{
    DMA2D_INPUT_PF_ARGB8888,
    DMA2D_INPUT_PF_RGB888,
    DMA2D_INPUT_PF_RGB565,
    DMA2D_INPUT_PF_ARGB1555,
    DMA2D_INPUT_PF_ARGB4444,
    DMA2D_INPUT_PF_L8,
    DMA2D_INPUT_PF_AL44,
    DMA2D_INPUT_PF_AL88,
    DMA2D_INPUT_PF_L4,
    DMA2D_INPUT_PF_A8,
    DMA2D_INPUT_PF_A4,
};

enum dma2d_output_pixel_format
{
    DMA2D_OUTPUT_PF_ARGB8888,
    DMA2D_OUTPUT_PF_RGB888,
    DMA2D_OUTPUT_PF_RGB565,
    DMA2D_OUTPUT_PF_ARGB1555,
    DMA2D_OUTPUT_PF_ARGB4444,
};

//------------------------------------------------------------------------------

struct dms2d_fill_cfg
{
    uint8_t *dst;
    uint32_t lines;
    uint32_t pixels_per_line;
    uint32_t dst_line_offset; // max dst line length - pixels per line
    uint8_t alha;
    uint8_t r;
    uint8_t g;
    uint8_t b;
    enum dma2d_output_pixel_format pixel_format;
};

struct dms2d_copy_cfg
{
    const uint8_t *src;
    uint8_t *dst;
    uint32_t lines;
    uint32_t pixels_per_line;
    uint32_t src_line_offset; // max src line length - pixels per line
    uint32_t dst_line_offset; // max dst line length - pixels per line
    enum dma2d_input_pixel_format pixel_format;
};

struct dms2d_blend_cfg
{
    const uint8_t *src;
    uint8_t *dst;
    uint32_t lines;
    uint32_t pixels_per_line;
    uint32_t src_line_offset; // max src line length - pixels per line
    uint32_t dst_line_offset; // max dst line length - pixels per line
    bool overide_src_alpha;
    uint8_t src_alpha;
    enum dma2d_input_pixel_format src_pixel_format;
    enum dma2d_output_pixel_format dst_pixel_format;
};

//------------------------------------------------------------------------------

/// @brief Initializes DMA2D
/// @param finish_cb DMA2D transfer finished callback
/// @param irq_priority DMA2D global interrupt preemption priority
void dma2d_init(dma2d_transfer_finished_cb finish_cb, uint32_t irq_priority);

/// @brief Fills given buffer with selected color
/// @param cfg operation configuration
/// @return true if operation scheduled successfully, otherwise false 
bool dma2d_fill(struct dms2d_fill_cfg *cfg);

/// @brief Copies given buffer to another buffer 
/// @param cfg operation configuration
/// @return true if operation scheduled successfully, otherwise false 
bool dma2d_copy(struct dms2d_copy_cfg *cfg);

/// @brief Blends source and destination images with optional alpha overriding
/// @param cfg operation configuration
/// @return true if operation scheduled successfully, otherwise false 
bool dma2d_blend(struct dms2d_blend_cfg *cfg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* DMA2D_H_ */

//------------------------------------------------------------------------------
