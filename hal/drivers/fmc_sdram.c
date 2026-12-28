//------------------------------------------------------------------------------

/// @file fmc_sdram.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "fmc_sdram.h"

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

struct fmc_sdram_ctx
{
    fmc_sdram_get_tick_cb get_tick;
};

static struct fmc_sdram_ctx ctx;

//------------------------------------------------------------------------------

bool fmc_sdram_init(struct fmc_cfg *cfg)
{
    if (!cfg || !cfg->get_tick)
        return false;

    if (cfg->io_init && !cfg->io_init())
        return false;

    ctx.get_tick = cfg->get_tick;

    RCC->AHB3ENR |= RCC_AHB3ENR_FMCEN;
    (void)(RCC->AHB3ENR & RCC_AHB3ENR_FMCEN);

    uint32_t sd_clock_period = cfg->sd_clock_period;
    if (cfg->sd_clock_period != FMC_SDRAM_CLOCK_DIS)
        sd_clock_period++;

    FMC_Bank5_6->SDCR[0] = (FMC_Bank5_6->SDCR[0] &
                            ~(FMC_SDCR1_SDCLK | FMC_SDCR1_RBURST | FMC_SDCR1_RPIPE)) |
                           ((sd_clock_period << FMC_SDCR1_SDCLK_Pos) |
                            ((uint32_t)cfg->read_burst << FMC_SDCR1_RBURST_Pos) |
                            ((uint32_t)cfg->read_pipe_delay << FMC_SDCR1_RPIPE_Pos));

    FMC_Bank5_6->SDCR[cfg->bank] = (FMC_Bank5_6->SDCR[cfg->bank] &
                                    ~(FMC_SDCR1_NC | FMC_SDCR1_NR | FMC_SDCR1_MWID |
                                      FMC_SDCR1_NB | FMC_SDCR1_CAS | FMC_SDCR1_WP)) |
                                   (((uint32_t)cfg->column_bits_number << FMC_SDCR1_NC_Pos) |
                                    ((uint32_t)cfg->row_bits_number << FMC_SDCR1_NR_Pos) |
                                    ((uint32_t)cfg->memory_data_width << FMC_SDCR1_MWID_Pos) |
                                    ((uint32_t)cfg->internal_bnank_number << FMC_SDCR1_NB_Pos) |
                                    ((cfg->cas_latency + 1U) << FMC_SDCR1_CAS_Pos) |
                                    ((uint32_t)cfg->write_protection << FMC_SDCR1_WP_Pos));

    FMC_Bank5_6->SDTR[0] = (FMC_Bank5_6->SDTR[0] & ~(FMC_SDTR1_TRC | FMC_SDTR1_TRP)) |
                           (((cfg->row_cycle_delay - 1U) << FMC_SDTR1_TRC_Pos) |
                            ((cfg->rp_delay) - 1U) << FMC_SDTR1_TRP_Pos);

    FMC_Bank5_6->SDTR[cfg->bank] = (FMC_Bank5_6->SDTR[cfg->bank] &
                                    ~(uint32_t)(FMC_SDTR1_TMRD | FMC_SDTR1_TXSR | FMC_SDTR1_TRAS | FMC_SDTR1_TRC |
                                                FMC_SDTR1_TWR | FMC_SDTR1_TRP | FMC_SDTR1_TRCD)) |
                                   (((cfg->load_to_active_delay) - 1U) |
                                    (((cfg->exit_self_refresh_delay) - 1U) << FMC_SDTR1_TXSR_Pos) |
                                    (((cfg->self_refresh_time) - 1U) << FMC_SDTR1_TRAS_Pos) |
                                    (((cfg->write_recovery_time) - 1U) << FMC_SDTR1_TWR_Pos) |
                                    (((cfg->rcd_delay) - 1U) << FMC_SDTR1_TRCD_Pos));

    return true;
};

bool fmc_sdram_send_cmd(struct fmc_cmd *cmd, uint32_t timeout)
{
    if (!cmd)
        return false;

    FMC_Bank5_6->SDCMR = ((FMC_Bank5_6->SDCMR) & ~(FMC_SDCMR_MODE | FMC_SDCMR_CTB2 | FMC_SDCMR_CTB1 | FMC_SDCMR_NRFS | FMC_SDCMR_MRD)) |
                         (((uint32_t)cmd->cmd_mode << FMC_SDCMR_MODE_Pos) |
                          ((cmd->cmd_target + 1U) << FMC_SDCMR_CTB2_Pos) |
                          (((cmd->auto_refresh_number) - 1U) << FMC_SDCMR_NRFS_Pos) |
                          ((cmd->mode_register_definition) << FMC_SDCMR_MRD_Pos));

    uint32_t tickstart = ctx.get_tick();

    while ((FMC_Bank5_6->SDSR & FMC_SDSR_BUSY))
    {
        if (timeout == 0xFFFFFFFFU)
            continue;

        if ((timeout == 0U) || ((ctx.get_tick() - tickstart) > timeout))
            return false;
    }

    return true;
}

void fmc_sdram_set_refresh_rate(uint32_t RefreshRate)
{
    FMC_Bank5_6->SDRTR = (FMC_Bank5_6->SDRTR & ~FMC_SDRTR_COUNT) | (RefreshRate << FMC_SDRTR_COUNT_Pos);
}

//------------------------------------------------------------------------------
