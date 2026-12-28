//------------------------------------------------------------------------------

/// @file sdio.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "sdio.h"

#include <stdint.h>

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

enum sdio_state
{
    SDIO_STATE_NONE = 0x00000000U,
    SDIO_STATE_READ_SINGLE_BLOCK = 0x00000001U,
    SDIO_STATE_READ_MULTIPLE_BLOCK = 0x00000002U,
    SDIO_STATE_WRITE_SINGLE_BLOCK = 0x00000010U,
    SDIO_STATE_WRITE_MULTIPLE_BLOCK = 0x00000020U,
};

//------------------------------------------------------------------------------

struct sdio_ctx
{
    enum sdio_state state;
    sdio_io_init_cb io_init_cb;
    sdio_get_tick_cb get_tick_cb;
    sdio_transfer_cplt_cb transfer_cplt_cb;
    sdio_dma_start_cb dma_start_cb;
};

static struct sdio_ctx ctx;

//------------------------------------------------------------------------------

static void dma_tx_tc_cb(void)
{
    SDIO->MASK |= SDIO_MASK_DATAENDIE;
}

static void dma_rx_tc_cb(void)
{
    /* Disable the DMA transfer for transmit request by setting the DMAEN bit in the SD DCTRL register */
    SDIO->DCTRL &= (uint32_t)~((uint32_t)SDIO_DCTRL_DMAEN);
    
    /* Clear all the static flags */
    SDIO->ICR = ((uint32_t)(SDIO_STA_DCRCFAIL | SDIO_STA_DTIMEOUT | SDIO_STA_TXUNDERR | SDIO_STA_RXOVERR | SDIO_STA_DATAEND | SDIO_STA_DBCKEND));
    
    ctx.state = SDIO_STATE_NONE;
    
    if (ctx.transfer_cplt_cb)
        ctx.transfer_cplt_cb(SDIO_TRANSFER_RES_RX_OK);
}

static void rx_tx_abort(void)
{
    /* Clear All flags */
    SDIO->ICR = ((uint32_t)(SDIO_STA_DCRCFAIL | SDIO_STA_DTIMEOUT | SDIO_STA_TXUNDERR | SDIO_STA_RXOVERR | SDIO_STA_DATAEND | SDIO_STA_DBCKEND));

    if (ctx.transfer_cplt_cb)
        ctx.transfer_cplt_cb(SDIO_TRANSFER_RES_ERR);
}

//------------------------------------------------------------------------------

void SDIO_IRQHandler(void)
{
    if (SDIO->STA & SDIO_STA_DATAEND)
    {
        SDIO->ICR = SDIO_STA_DATAEND;

        SDIO->MASK &= ~(SDIO_MASK_DATAENDIE | SDIO_MASK_DCRCFAILIE | SDIO_MASK_DTIMEOUTIE |
                        SDIO_MASK_TXUNDERRIE | SDIO_MASK_RXOVERRIE | SDIO_MASK_TXFIFOHEIE |
                        SDIO_MASK_RXFIFOHFIE | SDIO_MASK_STBITERRIE);

        SDIO->DCTRL &= ~(SDIO_DCTRL_DTEN);

        if (ctx.state & (SDIO_STATE_WRITE_SINGLE_BLOCK | SDIO_STATE_WRITE_MULTIPLE_BLOCK))
        {
            /* Disable the DMA transfer for transmit request by setting the DMAEN bit
            in the SD DCTRL register */
            SDIO->DCTRL &= (uint32_t)~((uint32_t)SDIO_DCTRL_DMAEN);

            ctx.state = SDIO_STATE_NONE;

            if (ctx.transfer_cplt_cb)
                ctx.transfer_cplt_cb(SDIO_TRANSFER_RES_TX_OK);
        }
    }
    else if ((SDIO->STA & (SDIO_STA_DCRCFAIL | SDIO_STA_DTIMEOUT | SDIO_STA_RXOVERR | SDIO_STA_TXUNDERR | SDIO_STA_STBITERR)) != 0)
    {
        /* Clear All flags */
        SDIO->ICR = ((uint32_t)(SDIO_STA_DCRCFAIL | SDIO_STA_DTIMEOUT | SDIO_STA_TXUNDERR | SDIO_STA_RXOVERR | SDIO_STA_DATAEND | SDIO_STA_DBCKEND)) | SDIO_STA_STBITERR;

        /* Disable all interrupts */
        SDIO->MASK &= ~(SDIO_MASK_DATAENDIE | SDIO_MASK_DCRCFAILIE | SDIO_MASK_DTIMEOUTIE | SDIO_MASK_TXUNDERRIE | SDIO_MASK_RXOVERRIE | SDIO_MASK_STBITERRIE);

        /* Abort the SD DMA channel */
        if (ctx.state != SDIO_STATE_NONE)
        {   
            /* TODO: Call dma_abort and handle abort in TC callback */
            rx_tx_abort();
        }

        ctx.state = SDIO_STATE_NONE;
    }
}

//------------------------------------------------------------------------------

enum sdio_result sdio_init(struct sdio_cfg *cfg)
{
    if (!cfg || !cfg->get_tick_cb || cfg->irq_priority >= (1UL << __NVIC_PRIO_BITS))
        return SDIO_RES_ERR_INVALID_PARAMETER;

    ctx.io_init_cb = cfg->io_init_cb;
    ctx.get_tick_cb = cfg->get_tick_cb;
    ctx.transfer_cplt_cb = cfg->transfer_cplt_cb;
    ctx.dma_start_cb = cfg->dma_start_cb;

    if (ctx.io_init_cb && !ctx.io_init_cb())
        return SDIO_RES_ERR_GENERAL_UNKNOWN_ERR;

    /* SDIO Init */
    RCC->APB2ENR |= RCC_APB2ENR_SDIOEN;
    (void)RCC->APB2ENR; /* Allow the peripheral clock to become active */

    /* SDIO interrupt Init */
    NVIC_SetPriority(SDIO_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), cfg->irq_priority, 0));
    NVIC_EnableIRQ(SDIO_IRQn);

    SDIO->CLKCR =
        (cfg->hw_flow_control_en ? SDIO_CLKCR_HWFC_EN : 0U) |
        (cfg->ck_on_rising_edge ? 0U : SDIO_CLKCR_NEGEDGE) |
        (cfg->bus_width_4b ? SDIO_CLKCR_WIDBUS_0 : 0U) |
        (cfg->clk_div_bypass ? SDIO_CLKCR_BYPASS : 0U) |
        (cfg->clk_always_en ? 0U : SDIO_CLKCR_PWRSAV) |
        cfg->clk_div;

    SDIO->CLKCR &= ~SDIO_CLKCR_CLKEN;
    SDIO->POWER = SDIO_POWER_PWRCTRL;
    SDIO->CLKCR |= SDIO_CLKCR_CLKEN;

    return SDIO_RES_OK;
}

void sdio_send_cmd(struct sdio_cmd *cmd)
{
    if (!cmd)
        return;

    SDIO->ARG = cmd->arg;

    SDIO->CMD &= ~(SDIO_CMD_CMDINDEX | SDIO_CMD_WAITRESP | SDIO_CMD_WAITPEND | SDIO_CMD_WAITINT | SDIO_CMD_CPSMEN | SDIO_CMD_SDIOSUSPEND);
    SDIO->CMD |= cmd->cmd_idx | cmd->resp_type | cmd->wait_for_irq | cmd->cmd_path_state_machine;
}

uint32_t sdio_get_cmd_resp(enum sdio_resp_word_idx idx)
{
    uint32_t tmp = (uint32_t)(&(SDIO->RESP1)) + idx;

    return (*(volatile uint32_t *)tmp);
}

uint32_t sdio_get_cmd_resp_idx(void)
{
    return SDIO->RESPCMD;
}

enum sdio_result sdio_wait_for_cmd_no_resp(uint32_t timeout)
{
    /* 8 is the number of required instructions cycles for the below loop statement */
    uint32_t count = timeout * (SystemCoreClock / 8U / 1000U);

    do
    {
        if (count-- == 0U)
            return SDIO_RES_ERR_TIMEOUT;

    } while (!(SDIO->STA & SDIO_STA_CMDSENT));

    /* Clear all the static flags */
    SDIO->ICR = ((uint32_t)(SDIO_STA_CCRCFAIL | SDIO_STA_CTIMEOUT | SDIO_STA_CMDREND | SDIO_STA_CMDSENT));

    return SDIO_RES_OK;
}

enum sdio_result sdio_wait_for_cmd_resp(uint32_t timeout, bool check_crc)
{
    /* 8 is the number of required instructions cycles for the below loop statement. */
    enum sdio_result ret = SDIO_RES_OK;
    uint32_t count = timeout * (SystemCoreClock / 8U / 1000U);
    uint32_t sta_reg = 0;

    do
    {
        if (count-- == 0U)
        {
            ret = SDIO_RES_ERR_TIMEOUT;
            break;
        }

        sta_reg = SDIO->STA;
    } 
    while (((sta_reg & (SDIO_STA_CCRCFAIL | SDIO_STA_CMDREND | SDIO_STA_CTIMEOUT)) == 0U) || ((sta_reg & SDIO_STA_CMDACT) != 0U));

    if ((SDIO->STA & SDIO_STA_CTIMEOUT))
    {
        /* Card is SD V2.0 compliant */
        SDIO->ICR = SDIO_ICR_CTIMEOUTC;

        ret = SDIO_RES_ERR_CMD_RSP_TIMEOUT;
    }
    else if (check_crc && (SDIO->STA & SDIO_STA_CCRCFAIL))
    {
        /* Card is SD V2.0 compliant */
        SDIO->ICR = SDIO_STA_CCRCFAIL;

        ret = SDIO_RES_ERR_CMD_CRC_FAIL;
    }

    /* Clear all the static flags */
    SDIO->ICR = ((uint32_t)(SDIO_STA_CCRCFAIL | SDIO_STA_CTIMEOUT | SDIO_STA_CMDREND | SDIO_STA_CMDSENT));

    return ret;
}

void sdio_config_data(struct sdio_data_cfg *data)
{
    if (!data)
        return;

    SDIO->DTIMER = data->data_timeout;
    SDIO->DLEN = data->data_length;

    SDIO->DCTRL &= ~(SDIO_DCTRL_DTEN | SDIO_DCTRL_DTDIR | SDIO_DCTRL_DTMODE | SDIO_DCTRL_DBLOCKSIZE);
    SDIO->DCTRL |= data->data_dir | data->data_mode | data->data_block_size | data->dpsm;
}

enum sdio_result sdio_receive_data(uint32_t *data)
{
    if (!data)
        return SDIO_RES_ERR_INVALID_PARAMETER;

    uint32_t index = 0U;

    uint32_t tickstart = ctx.get_tick_cb();
    while (!(SDIO->STA & (SDIO_STA_RXOVERR | SDIO_STA_DCRCFAIL | SDIO_STA_DTIMEOUT)))
    {
        if (SDIO->STA & SDIO_STA_RXDAVL)
        {
            *(data + index) = SDIO->FIFO;
            index++;
        }
        else if (!(SDIO->STA & SDIO_STA_RXACT))
            break;

        if ((ctx.get_tick_cb() - tickstart) >= 0xFFFFFFFFU)
            return SDIO_RES_ERR_TIMEOUT;
    }

    if (SDIO->STA & SDIO_STA_DTIMEOUT || (SDIO->STA & SDIO_STA_STBITERR))
    {
        SDIO->ICR = SDIO_STA_DTIMEOUT;
        return SDIO_RES_ERR_DATA_TIMEOUT;
    }
    
    if (SDIO->STA & SDIO_STA_DCRCFAIL)
    {
        SDIO->ICR = SDIO_STA_DCRCFAIL;
        return SDIO_RES_ERR_DATA_CRC_FAIL;
    }
    
    if (SDIO->STA & SDIO_STA_RXOVERR)
    {
        SDIO->ICR = SDIO_STA_RXOVERR;
        return SDIO_RES_ERR_RX_OVERRUN;
    }

    /* No error flag set */
    /* Clear all the static flags */
    SDIO->ICR = ((uint32_t)(SDIO_STA_DCRCFAIL | SDIO_STA_DTIMEOUT | SDIO_STA_TXUNDERR | SDIO_STA_RXOVERR | SDIO_STA_DATAEND | SDIO_STA_DBCKEND));

    return SDIO_RES_OK;
}

enum sdio_result sdio_block_write_start(uint8_t *data, uint32_t block_count)
{
    if (!data || block_count == 0)
        return SDIO_RES_ERR_INVALID_PARAMETER;

    ctx.state = block_count > 1U ? SDIO_STATE_WRITE_MULTIPLE_BLOCK : SDIO_STATE_WRITE_SINGLE_BLOCK;

    SDIO->DCTRL = 0U;
    SDIO->MASK |= SDIO_MASK_DCRCFAILIE | SDIO_MASK_DTIMEOUTIE | SDIO_MASK_TXUNDERRIE | SDIO_MASK_STBITERRIE;

    /* Enable SDIO DMA transfer */
    SDIO->DCTRL |= SDIO_DCTRL_DMAEN;

    /* Enable the DMA Channel */
    if (!ctx.dma_start_cb || !ctx.dma_start_cb((uint32_t)data, (uint32_t)&SDIO->FIFO, true, block_count, dma_tx_tc_cb))
    {
        SDIO->MASK &= ~(SDIO_MASK_DCRCFAILIE | SDIO_MASK_DTIMEOUTIE | SDIO_MASK_TXUNDERRIE | SDIO_MASK_STBITERRIE);
        SDIO->ICR = ((uint32_t)(SDIO_STA_CCRCFAIL | SDIO_STA_DCRCFAIL | SDIO_STA_CTIMEOUT |
                                SDIO_STA_DTIMEOUT | SDIO_STA_TXUNDERR | SDIO_STA_RXOVERR |
                                SDIO_STA_CMDREND | SDIO_STA_CMDSENT | SDIO_STA_DATAEND |
                                SDIO_STA_DBCKEND | SDIO_STA_SDIOIT));
        
        ctx.state = SDIO_STATE_NONE;
        return SDIO_RES_ERR_DMA;
    }

    struct sdio_data_cfg config = 
    {
        .data_timeout = 0xFFFFFFFFU,
        .data_length = 512 * block_count,
        .data_block_size = SDIO_DATA_BLOCK_SIZE_512B,
        .data_dir = SDIO_DATA_TRANSFER_DIR_TO_CARD,
        .data_mode = SDIO_DATA_TRANSFER_MODE_BLOCK,
        .dpsm = SDIO_DATA_DPSM_ENABLE
    };
    
    sdio_config_data(&config);

    return SDIO_RES_OK;
}

enum sdio_result sdio_block_read_start(uint8_t *data, uint32_t block_count)
{
    if (!data || block_count == 0)
        return SDIO_RES_ERR_INVALID_PARAMETER;

    SDIO->DCTRL = 0U;
    SDIO->MASK |= (SDIO_MASK_DCRCFAILIE | SDIO_MASK_DTIMEOUTIE | SDIO_MASK_RXOVERRIE | SDIO_MASK_DATAENDIE | SDIO_MASK_STBITERRIE);

    if (!ctx.dma_start_cb || !ctx.dma_start_cb((uint32_t)data, (uint32_t)&SDIO->FIFO, false, block_count, dma_rx_tc_cb))
    {
        SDIO->MASK &= ~(SDIO_MASK_DCRCFAILIE | SDIO_MASK_DTIMEOUTIE | SDIO_MASK_RXOVERRIE | SDIO_MASK_DATAENDIE);
        SDIO->ICR = ((uint32_t)(SDIO_STA_CCRCFAIL | SDIO_STA_DCRCFAIL | SDIO_STA_CTIMEOUT |
                                SDIO_STA_DTIMEOUT | SDIO_STA_TXUNDERR | SDIO_STA_RXOVERR |
                                SDIO_STA_CMDREND | SDIO_STA_CMDSENT | SDIO_STA_DATAEND |
                                SDIO_STA_DBCKEND | SDIO_STA_SDIOIT));

        return SDIO_RES_ERR_DMA;
    }

    /* Enable SD DMA transfer */
    SDIO->DCTRL |= SDIO_DCTRL_DMAEN;

    struct sdio_data_cfg config = 
    {
        .data_timeout = 0xFFFFFFFFU,
        .data_length = 512 * block_count,
        .data_block_size = SDIO_DATA_BLOCK_SIZE_512B,
        .data_dir = SDIO_DATA_TRANSFER_DIR_TO_SDIO,
        .data_mode = SDIO_DATA_TRANSFER_MODE_BLOCK,
        .dpsm = SDIO_DATA_DPSM_ENABLE
    };
    
    sdio_config_data(&config);

    ctx.state = (block_count > 1U) ? SDIO_STATE_READ_MULTIPLE_BLOCK : SDIO_STATE_READ_SINGLE_BLOCK;

    return SDIO_RES_OK;
}

//------------------------------------------------------------------------------
