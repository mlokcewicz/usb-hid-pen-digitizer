//------------------------------------------------------------------------------

/// @file is42S16400j.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef IS42S16400J_H_
#define IS42S16400J_H_

//------------------------------------------------------------------------------

#include <stdint.h>

//------------------------------------------------------------------------------

#define IS42S16400J_REFRESH_NUMBER 2U
#define IS42S16400J_REFRESH_PERIOD_MS 64U
#define IS42S16400J_ROWS 4096U
#define IS42S16400J_SIZE_BYTES 0x800000    		    

//------------------------------------------------------------------------------

#define IS42S16400J_BURST_LENGTH_1 0U
#define IS42S16400J_BURST_LENGTH_2 1U
#define IS42S16400J_BURST_LENGTH_4 2U
#define IS42S16400J_BURST_LENGTH_8 3U
#define IS42S16400J_BURST_LENGTH_FULL_PAGE 7U

#define IS42S16400J_BURST_TYPE_SEQUENTIAL 0U
#define IS42S16400J_BURST_TYPE_INTERLEAVED 1U

#define IS42S16400J_CAS_LATENCY_2 2U
#define IS42S16400J_CAS_LATENCY_3 3U

#define IS42S16400J_WRITE_BURST_MODE_PROGRAMMED 0U
#define IS42S16400J_WRITE_BURST_MODE_SINGLE 1U

#define IS42S16400J_MODE_REGISTER(burst_length, burst_type, cas_latency, write_burst_mode) \
    ((uint32_t)(burst_length) | \
     ((uint32_t)(burst_type) << 3U) | \
     ((uint32_t)(cas_latency) << 4U) | \
     ((uint32_t)(write_burst_mode) << 9U))

//------------------------------------------------------------------------------

#endif /* IS42S16400J_H_ */

//------------------------------------------------------------------------------
