//------------------------------------------------------------------------------

/// @file dma.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef DMA_H_
#define DMA_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

typedef void (*dma_tc_cb)(void);
typedef void (*dma_ht_cb)(void);
typedef void (*dma_transfer_error_cb)(void);
typedef void (*dma_fifo_error_cb)(void);
typedef void (*dma_direct_mode_error_cb)(void);

//------------------------------------------------------------------------------

enum dma_instance
{
    DMA_INSTANCE_1,
    DMA_INSTANCE_2,
};

enum dma_stream
{
    DMA_STREAM_0,
    DMA_STREAM_1,
    DMA_STREAM_2,
    DMA_STREAM_3,
    DMA_STREAM_4,
    DMA_STREAM_5,
    DMA_STREAM_6,
    DMA_STREAM_7,
};

enum dma_data_size
{
    DMA_DATA_SIZE_8_BIT = 0b00,
    DMA_DATA_SIZE_16_BIT = 0b01,
    DMA_DATA_SIZE_32_BIT = 0b10,
};

enum dma_burst_size
{
    DMA_BURST_SINGLE,
    DMA_BURST_INCR4,
    DMA_BURST_INCR8,
    DMA_BURST_INCR16,
};

enum dma_fifo_threshold
{
    DMA_FIFO_THR_1_4,
    DMA_FIFO_THR_1_2,
    DMA_FIFO_THR_3_4,
    DMA_FIFO_THR_FULL,
};

enum dma_direction
{
    DMA_PERIPHERAL_TO_MEMORY,
    DMA_MEMORY_TO_PERIPHERAL,
    DMA_MEMORY_TO_MEMORY,
};

enum dma_priority
{
    DMA_PRIORITY_LOW,
    DMA_PRIORITY_MEDIUM,
    DMA_PRIORITY_HIGH,
    DMA_PRIORITY_VERY_HIGH,
};

enum dma_channel_request
{
    DMA_CHANNEL_REQUEST_0,
    DMA_CHANNEL_REQUEST_1,
    DMA_CHANNEL_REQUEST_2,
    DMA_CHANNEL_REQUEST_3,
    DMA_CHANNEL_REQUEST_4,
    DMA_CHANNEL_REQUEST_5,
    DMA_CHANNEL_REQUEST_6,
    DMA_CHANNEL_REQUEST_7,
};

struct dma_stream_cfg
{
    enum dma_instance inst;
    enum dma_stream stream;
    enum dma_channel_request channel;
    uintptr_t peripheral_address;
    uintptr_t memory_address_0;
    uintptr_t memory_address_1;
    uint32_t count;
    enum dma_data_size peripheral_size;
    enum dma_data_size memory_size;
    enum dma_direction direction;
    enum dma_priority priority;
    enum dma_burst_size periph_burst;
    enum dma_burst_size memory_burst;
    enum dma_fifo_threshold fifo_thr;
    bool direct_mode_disable;
    bool periph_inc_offset;
    bool memory_increment;
    bool peripheral_increment;
    bool circular;
    bool peripheral_flow_ctrl;
    bool double_buffer;
    
    uint8_t irq_priority;
    
    dma_tc_cb tc; 
    dma_ht_cb ht;
    dma_transfer_error_cb transfer_error;
    dma_fifo_error_cb fifo_error;
    dma_direct_mode_error_cb direct_mode_error;
};

/// @brief Enables the clock for the selected DMA controller
/// @param inst DMA controller
void dma_init(enum dma_instance inst);

/// @brief Configures the selected DMA channel and leaves it disabled
/// @param cfg Channel configuration; count is 1 to 65535 data items, not bytes
/// @return false for invalid configuration, otherwise true
bool dma_stream_config(const struct dma_stream_cfg *cfg);

/// @brief Enables or disables the selected DMA channel
/// @param inst DMA controller
/// @param channel DMA channel
/// @param enable true to enable, false to disable
/// @return false for invalid arguments, otherwise true
bool dma_stream_enable(enum dma_instance inst, enum dma_stream channel, bool enable);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* DMA_H_ */

//------------------------------------------------------------------------------
