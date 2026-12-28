//------------------------------------------------------------------------------

/// @file sdram.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "sdram.h"

//------------------------------------------------------------------------------

#define SDRAM_CMD_TIMEOUT 0xFFFU

//------------------------------------------------------------------------------

bool sdram_init(struct sdram_cfg *cfg)
{
    if (!cfg || !cfg->send_cmd || !cfg->set_refresh_rate || !cfg->delay || !cfg->refresh_number || !cfg->rows || !cfg->sdram_clk || !cfg->refresh_period_ms)
        return false;

    uint64_t refresh_rate = (uint64_t)cfg->refresh_period_ms * cfg->sdram_clk / ((uint64_t)cfg->rows * 1000U);
    if (!refresh_rate || refresh_rate > UINT32_MAX)
        return false;

    struct sdram_cmd cmd =
    {
        .cmd_mode = SDRAM_CMD_MODE_CLK_ENABLE,
    };

    if (!cfg->send_cmd(&cmd, SDRAM_CMD_TIMEOUT))
        return false;

    cfg->delay(1U);

    cmd.cmd_mode = SDRAM_CMD_MODE_PALL;
    if (!cfg->send_cmd(&cmd, SDRAM_CMD_TIMEOUT))
        return false;

    cmd.cmd_mode = SDRAM_CMD_MODE_AUTOREFRESH;
    cmd.auto_refresh_number = cfg->refresh_number;
    if (!cfg->send_cmd(&cmd, SDRAM_CMD_TIMEOUT))
        return false;

    cmd.cmd_mode = SDRAM_CMD_MODE_LOAD;
    cmd.mode_register_definition = cfg->mode_register_definition;
    if (!cfg->send_cmd(&cmd, SDRAM_CMD_TIMEOUT))
        return false;

    cfg->set_refresh_rate((uint32_t)refresh_rate);

    return true;
}

//------------------------------------------------------------------------------
