//------------------------------------------------------------------------------

/// @file sdram.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef SDRAM_H_
#define SDRAM_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

enum sdram_cmd_mode
{
    SDRAM_CMD_MODE_NORMAL,
    SDRAM_CMD_MODE_CLK_ENABLE,
    SDRAM_CMD_MODE_PALL,
    SDRAM_CMD_MODE_AUTOREFRESH,
    SDRAM_CMD_MODE_LOAD,
    SDRAM_CMD_MODE_SELFREFRESH,
    SDRAM_CMD_MODE_POWERDOWN,
};

struct sdram_cmd
{
    enum sdram_cmd_mode cmd_mode;
    uint32_t auto_refresh_number;
    uint32_t mode_register_definition;
};

//------------------------------------------------------------------------------

typedef bool (*sdram_send_cmd_cb)(struct sdram_cmd *cmd, uint32_t timeout);
typedef void (*sdram_set_refresh_rate_cb)(uint32_t refresh_rate);
typedef void (*sdram_delay_cb)(uint32_t delay_ms);

//------------------------------------------------------------------------------

struct sdram_cfg
{
    uint32_t refresh_number;
    uint32_t mode_register_definition;
    uint32_t refresh_period_ms;
    uint32_t rows;
    uint32_t sdram_clk;
    sdram_send_cmd_cb send_cmd;
    sdram_set_refresh_rate_cb set_refresh_rate;
    sdram_delay_cb delay;
};

//------------------------------------------------------------------------------

/// @brief Initializes SDRAM and configures its refresh interval through callbacks
/// @param cfg memory configuration; refresh_period_ms is in ms and sdram_clk is in Hz
/// @note The refresh callback receives the interval in SDRAM clock cycles
/// @return true on success, false for invalid configuration or a command failure
bool sdram_init(struct sdram_cfg *cfg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* SDRAM_H_ */

//------------------------------------------------------------------------------
