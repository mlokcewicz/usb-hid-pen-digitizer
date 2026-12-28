//------------------------------------------------------------------------------

/// @file fmc_sdram.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef FMC_SDRAM_H_
#define FMC_SDRAM_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

#define FMC_SDRAM_BANK1_ADDR         0xC0000000    
#define FMC_SDRAM_BANK2_ADDR         0xD0000000

//------------------------------------------------------------------------------

typedef bool (*fmc_sdram_io_init_cb)(void);
typedef uint32_t (*fmc_sdram_get_tick_cb)(void);

//------------------------------------------------------------------------------

enum fmc_sdram_bank
{
    FMC_SDRAM_BANK_1,
    FMC_SDRAM_BANK_2,
};

enum fmc_sdram_col_bits
{
    FMC_SDRAM_COL_BITS_NUM_8,
    FMC_SDRAM_COL_BITS_NUM_9,
    FMC_SDRAM_COL_BITS_NUM_10,
    FMC_SDRAM_COL_BITS_NUM_11,
};

enum fmc_sdram_row_bits
{
    FMC_SDRAM_ROW_BITS_NUM11,
    FMC_SDRAM_ROW_BITS_NUM12,
    FMC_SDRAM_ROW_BITS_NUM13,
};

enum fmc_sdram_bus_width
{
    FMC_SDRAM_MEMORY_BUS_WIDTH_8,
    FMC_SDRAM_MEMORY_BUS_WIDTH_16,
    FMC_SDRAM_MEMORY_BUS_WIDTH_32,
};

enum fmc_sdram_internal_banks
{

    FMC_SDRAM_INTERNAL_BANKS_NUM_2,
    FMC_SDRAM_INTERNAL_BANKS_NUM_4,
};

enum fmc_sdram_cas_latency
{
    FMC_SDRAM_CAS_LATENCY1,
    FMC_SDRAM_CAS_LATENCY2,
    FMC_SDRAM_CAS_LATENCY3,
};

enum fmc_sdram_write_protection
{
    FMC_SDRAM_WRITE_PROTECTION_DIS,
    FMC_SDRAM_WRITE_PROTECTION_EN,
};

enum fmc_sdram_clk_period
{
    FMC_SDRAM_CLOCK_DIS,
    FMC_SDRAM_CLOCK_PERIOD2,
    FMC_SDRAM_CLOCK_PERIOD3,
};

enum fmc_sdram_read_burst
{

    FMC_SDRAM_RBURST_DIS,
    FMC_SDRAM_RBURST_EN,
};

enum fmc_sdram_read_pipe_delay
{
    FMC_SDRAM_RPIPE_DELAY0,
    FMC_SDRAM_RPIPE_DELAY1,
    FMC_SDRAM_RPIPE_DELAY2,
};

enum fmc_sdram_cmd_mode
{
    FMC_SDRAM_CMD_MODE_NORMAL,
    FMC_SDRAM_CMD_MODE_CLK_ENABLE,
    FMC_SDRAM_CMD_MODE_PALL,
    FMC_SDRAM_CMD_MODE_AUTOREFRESH,
    FMC_SDRAM_CMD_MODE_LOAD,
    FMC_SDRAM_CMD_MODE_SELFREFRESH,
    FMC_SDRAM_CMD_MODE_POWERDOWN,
};

enum fmc_sdram_cmd_target
{
    FMC_SDRAM_CMD_TARGET_BANK_2,
    FMC_SDRAM_CMD_TARGET_BANK_1,
    FMC_SDRAM_CMD_TARGET_BANK_1_2,
};

//------------------------------------------------------------------------------

struct fmc_cfg
{
    enum fmc_sdram_bank bank;
    enum fmc_sdram_col_bits column_bits_number;
    enum fmc_sdram_row_bits row_bits_number;
    enum fmc_sdram_bus_width memory_data_width;
    enum fmc_sdram_internal_banks internal_bnank_number;
    enum fmc_sdram_cas_latency cas_latency;
    enum fmc_sdram_write_protection write_protection;
    enum fmc_sdram_clk_period sd_clock_period;
    enum fmc_sdram_read_burst read_burst;
    enum fmc_sdram_read_pipe_delay read_pipe_delay;
    uint32_t load_to_active_delay;
    uint32_t exit_self_refresh_delay;
    uint32_t self_refresh_time;
    uint32_t row_cycle_delay;
    uint32_t write_recovery_time;
    uint32_t rp_delay;
    uint32_t rcd_delay;
    fmc_sdram_io_init_cb io_init;
    fmc_sdram_get_tick_cb get_tick;
};

struct fmc_cmd
{
    enum fmc_sdram_cmd_mode cmd_mode;
    enum fmc_sdram_cmd_target cmd_target;
    uint32_t auto_refresh_number;
    uint32_t mode_register_definition;
};

//------------------------------------------------------------------------------

/// @brief Sends an SDRAM command and waits for completion
/// @param cmd command mode, target banks and command parameters
/// @param timeout timeout in milliseconds; UINT32_MAX disables the timeout
/// @return true on completion, false for a null command or timeout
bool fmc_sdram_send_cmd(struct fmc_cmd *cmd, uint32_t timeout);

/// @brief Configures the FMC SDRAM controller and timings
/// @param cfg SDRAM configuration and optional I/O initialization callback
/// @return true on success, false for a null configuration or I/O initialization failure
bool fmc_sdram_init(struct fmc_cfg *cfg);

/// @brief Sets the SDRAM refresh timer count
/// @param RefreshRate refresh counter value
void fmc_sdram_set_refresh_rate(uint32_t RefreshRate);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* FMC_SDRAM_H_ */

//------------------------------------------------------------------------------
