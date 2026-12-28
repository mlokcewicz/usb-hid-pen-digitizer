//------------------------------------------------------------------------------

/// @file sd_card_sdio.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "sd_card_sdio.h"

#include <string.h>

//------------------------------------------------------------------------------

#define SD_CARD_SDIO_CMD_ITEM(cmd_idx, cmd_response_type, cmd_check_crc, cmd_check_idx, cmd_resp_words) {.idx = cmd_idx, .cmd_resp_type = cmd_response_type, .check_crc = cmd_check_crc, .check_idx = cmd_check_idx, .resp_words = cmd_resp_words}

#define SD_CARD_SDIO_MAX_VOLT_TRIAL 0x0000FFFFU

#define SD_CARD_SDIO_CMD_GO_IDLE_STATE                0U    /*!< Resets the SD memory card.                                                               */
#define SD_CARD_SDIO_CMD_SEND_OP_COND                 1U    /*!< Sends host capacity support information and activates the card's initialization process. */
#define SD_CARD_SDIO_CMD_ALL_SEND_CID                 2U    /*!< Asks any card connected to the host to send the CID numbers on the CMD line.             */
#define SD_CARD_SDIO_CMD_SET_REL_ADDR                 3U    /*!< Asks the card to publish a new relative address (RCA).                                   */
#define SD_CARD_SDIO_CMD_SET_DSR                      4U    /*!< Programs the DSR of all cards.                                                           */
#define SD_CARD_SDIO_CMD_SDMMC_SEN_OP_COND            5U    /*!< Sends host capacity support information (HCS) and asks the accessed card to send its
                                                          operating condition register (OCR) content in the response on the CMD line.              */
#define SD_CARD_SDIO_CMD_HS_SWITCH                    6U    /*!< Checks switchable function (mode 0) and switch card function (mode 1).                   */
#define SD_CARD_SDIO_CMD_SEL_DESEL_CARD               7U    /*!< Selects the card by its own relative address and gets deselected by any other address    */
#define SD_CARD_SDIO_CMD_HS_SEND_EXT_CSD              8U    /*!< Sends SD Memory Card interface condition, which includes host supply voltage information
                                                          and asks the card whether card supports voltage.                                         */
#define SD_CARD_SDIO_CMD_SEND_CSD                     9U    /*!< Addressed card sends its card specific data (CSD) on the CMD line.                       */
#define SD_CARD_SDIO_CMD_SEND_CID                     10U   /*!< Addressed card sends its card identification (CID) on the CMD line.                      */
#define SD_CARD_SDIO_CMD_READ_DAT_UNTIL_STOP          11U   /*!< SD card doesn't support it.                                                              */
#define SD_CARD_SDIO_CMD_STOP_TRANSMISSION            12U   /*!< Forces the card to stop transmission.                                                    */
#define SD_CARD_SDIO_CMD_SEND_STATUS                  13U   /*!< Addressed card sends its status register.                                                */
#define SD_CARD_SDIO_CMD_HS_BUSTEST_READ              14U   /*!< Reserved                                                                                 */
#define SD_CARD_SDIO_CMD_GO_INACTIVE_STATE            15U   /*!< Sends an addressed card into the inactive state.                                         */
#define SD_CARD_SDIO_CMD_SET_BLOCKLEN                 16U   /*!< Sets the block length (in bytes for SDSC) for all following block commands
                                                          (read, write, lock). Default block length is fixed to 512 Bytes. Not effective 
                                                          for SDHS and SDXC.                                                                       */
#define SD_CARD_SDIO_CMD_READ_SINGLE_BLOCK            17U   /*!< Reads single block of size selected by SET_BLOCKLEN in case of SDSC, and a block of
                                                          fixed 512 bytes in case of SDHC and SDXC.                                                */
#define SD_CARD_SDIO_CMD_READ_MULT_BLOCK              18U   /*!< Continuously transfers data blocks from card to host until interrupted by
                                                          STOP_TRANSMISSION command.                                                               */
#define SD_CARD_SDIO_CMD_HS_BUSTEST_WRITE             19U   /*!< 64 bytes tuning pattern is sent for SDR50 and SDR104.                                    */
#define SD_CARD_SDIO_CMD_WRITE_DAT_UNTIL_STOP         20U   /*!< Speed class control command.                                                             */
#define SD_CARD_SDIO_CMD_SET_BLOCK_COUNT              23U   /*!< Specify block count for CMD18 and CMD25.                                                 */
#define SD_CARD_SDIO_CMD_WRITE_SINGLE_BLOCK           24U   /*!< Writes single block of size selected by SET_BLOCKLEN in case of SDSC, and a block of
                                                          fixed 512 bytes in case of SDHC and SDXC.                                                */
#define SD_CARD_SDIO_CMD_WRITE_MULT_BLOCK             25U   /*!< Continuously writes blocks of data until a STOP_TRANSMISSION follows.                    */
#define SD_CARD_SDIO_CMD_PROG_CID                     26U   /*!< Reserved for manufacturers.                                                              */
#define SD_CARD_SDIO_CMD_PROG_CSD                     27U   /*!< Programming of the programmable bits of the CSD.                                         */
#define SD_CARD_SDIO_CMD_SET_WRITE_PROT               28U   /*!< Sets the write protection bit of the addressed group.                                    */
#define SD_CARD_SDIO_CMD_CLR_WRITE_PROT               29U   /*!< Clears the write protection bit of the addressed group.                                  */
#define SD_CARD_SDIO_CMD_SEND_WRITE_PROT              30U   /*!< Asks the card to send the status of the write protection bits.                           */
#define SD_CARD_SDIO_CMD_SD_ERASE_GRP_START           32U   /*!< Sets the address of the first write block to be erased. (For SD card only).              */
#define SD_CARD_SDIO_CMD_SD_ERASE_GRP_END             33U   /*!< Sets the address of the last write block of the continuous range to be erased.           */
#define SD_CARD_SDIO_CMD_ERASE_GRP_START              35U   /*!< Sets the address of the first write block to be erased. Reserved for each command
                                                          system set by switch function command (CMD6).                                            */
#define SD_CARD_SDIO_CMD_ERASE_GRP_END                36U   /*!< Sets the address of the last write block of the continuous range to be erased.
                                                          Reserved for each command system set by switch function command (CMD6).                  */
#define SD_CARD_SDIO_CMD_ERASE                        38U   /*!< Reserved for SD security applications.                                                   */
#define SD_CARD_SDIO_CMD_FAST_IO                      39U   /*!< SD card doesn't support it (Reserved).                                                   */
#define SD_CARD_SDIO_CMD_GO_IRQ_STATE                 40U   /*!< SD card doesn't support it (Reserved).                                                   */
#define SD_CARD_SDIO_CMD_LOCK_UNLOCK                  42U   /*!< Sets/resets the password or lock/unlock the card. The size of the data block is set by
                                                          the SET_BLOCK_LEN command.                                                               */
#define SD_CARD_SDIO_CMD_APP_CMD                      55U   /*!< Indicates to the card that the next command is an application specific command rather
                                                          than a standard command.                                                                 */
#define SD_CARD_SDIO_CMD_GEN_CMD                      56U   /*!< Used either to transfer a data block to the card or to get a data block from the card
                                                          for general purpose/application specific commands.                                       */
#define SD_CARD_SDIO_CMD_NO_CMD                       64U   /*!< No command     */

#define SD_CARD_SDIO_CMD_APP_SD_SET_BUSWIDTH          6U    /*!< (ACMD6) Defines the data bus width to be used for data transfer. The allowed data bus
                                                           widths are given in SCR register.                                                       */
#define SD_CARD_SDIO_CMD_SD_APP_STATUS                13U   /*!< (ACMD13) Sends the SD status.                                                            */
#define SD_CARD_SDIO_CMD_SD_APP_SEND_NUM_WRITE_BLOCKS 22U   /*!< (ACMD22) Sends the number of the written (without errors) write blocks. Responds with
                                                          32bit+CRC data block.                                                                    */
#define SD_CARD_SDIO_CMD_SD_APP_OP_COND               41U   /*!< (ACMD41) Sends host capacity support information (HCS) and asks the accessed card to
                                                          send its operating condition register (OCR) content in the response on the CMD line.     */
#define SD_CARD_SDIO_CMD_SD_APP_SET_CLR_CARD_DETECT   42U   /*!< (ACMD42) Connect/Disconnect the 50 KOhm pull-up resistor on CD/DAT3 (pin 1) of the card  */
#define SD_CARD_SDIO_CMD_SD_APP_SEND_SCR              51U   /*!< Reads the SD Configuration Register (SCR).                                               */
#define SD_CARD_SDIO_CMD_SDMMC_RW_DIRECT              52U   /*!< For SD I/O card only, reserved for security specification.                               */
#define SD_CARD_SDIO_CMD_SDMMC_RW_EXTENDED            53U   /*!< For SD I/O card only, reserved for security specification.                               */

//------------------------------------------------------------------------------

struct sd_reg_ocr
{
    uint16_t reserved1 : 15;
    uint16_t accepted_voltage : 9;
    uint8_t s18a : 1;
    uint8_t reserved2 : 2;
    uint8_t co2t : 1;
    uint8_t reserved3 : 1;
    uint8_t uhs_ii_card_status : 1;
    uint8_t ccs : 1;
    uint8_t card_power_up_status_busy : 1;
} __attribute__((__packed__));

struct sd_reg_cid
{
    uint8_t always_one : 1;
    uint8_t crc : 7;
    uint16_t mdt : 12;
    uint8_t reserved1 : 4;
    uint32_t psn : 32;
    uint8_t prv : 8;
    char pnm[5];
    char oid[2];
    uint8_t mid : 8;
} __attribute__((__packed__));

struct sd_reg_csd_v_1_0
{
    uint8_t always_one : 1;
    uint8_t crc : 7;
    uint8_t reserved4 : 2;
    uint8_t file_format : 2;
    uint8_t tmp_write_protect : 1;
    uint8_t perm_write_protect : 1;
    uint8_t copy : 1;
    uint8_t file_format_grp : 1;
    uint8_t reserved3 : 5;
    uint8_t write_bl_partial : 1;
    uint8_t write_bl_len : 4;
    uint8_t r2w_factor : 3;
    uint8_t reserved2 : 2;
    uint8_t wp_grp_enable : 1;
    uint8_t wp_grp_size : 7;
    uint8_t sector_size : 7;
    uint8_t erase_blk_en : 1;
    uint8_t c_size_mult : 3;
    uint8_t vdd_w_curr_max : 3;
    uint8_t vdd_w_curr_min : 3;
    uint8_t vdd_r_curr_max : 3;
    uint8_t vdd_r_curr_min : 3;
    uint16_t c_size : 12;
    uint8_t reserved1 : 2;
    uint8_t dsr_imp : 1;
    uint8_t read_blk_misalign : 1;
    uint8_t write_blk_misalign : 1;
    uint8_t read_bl_partial : 1;
    uint8_t read_bl_len : 4;
    uint16_t ccc : 12;
    uint8_t tran_speed : 8;
    uint8_t nsac : 8;
    uint8_t taac : 8;
    uint8_t reserved0 : 6;
    uint8_t csd_structure : 2;
} __attribute__((__packed__));

struct sd_reg_csd_v_2_0
{
    uint8_t always_one : 1;
    uint8_t crc : 7;
    uint8_t reserved5 : 2;
    uint8_t file_format : 2;
    uint8_t tmp_write_protect : 1;
    uint8_t perm_write_protect : 1;
    uint8_t copy : 1;
    uint8_t file_format_grp : 1;
    uint8_t reserved4 : 5;
    uint8_t write_bl_partial : 1;
    uint8_t write_bl_len : 4;
    uint8_t r2w_factor : 3;
    uint8_t reserved3 : 2;
    uint8_t wp_grp_enable : 1;
    uint8_t wp_grp_size : 7;
    uint8_t sector_size : 7;
    uint8_t erase_blk_en : 1;
    uint8_t reserved2 : 1;
    uint32_t c_size : 22;
    uint8_t reserved1 : 6;
    uint8_t dsr_imp : 1;
    uint8_t read_blk_misalign : 1;
    uint8_t write_blk_misalign : 1;
    uint8_t read_bl_partial : 1;
    uint8_t read_bl_len : 4;
    uint16_t ccc : 12;
    uint8_t tran_speed : 8;
    uint8_t nsac : 8;
    uint8_t taac : 8;
    uint8_t reserved0 : 6;
    uint8_t csd_structure : 2;
} __attribute__((__packed__));

struct sd_reg_rca
{
    uint16_t rca;
} __attribute__((__packed__));

struct sd_reg_scr
{
    uint32_t reserved1 : 32;
    uint8_t cmd_support : 5;
    uint8_t resrved2 : 1;
    uint8_t sd_specx : 4;
    uint8_t sd_spec4 : 1;
    uint8_t ex_security : 4;
    uint8_t sd_spec3 : 1;
    uint8_t sd_bus_widths : 4;
    uint8_t sd_security : 3;
    uint8_t data_stat_after_erase : 1;
    uint8_t sd_spec : 4;
    uint8_t scr_structure : 4;
} __attribute__((__packed__));

//------------------------------------------------------------------------------


struct sd_card_sdio_ctx
{
    const struct sd_card_sdio_cmd_item commands[SD_CARD_SDIO_CMD_MAX];
    volatile bool transfer_read_finished;
    volatile bool transfer_write_finished;
    volatile bool transfer_error;
};

static struct sd_card_sdio_ctx ctx =
{
    .commands =
    {
        [SD_CARD_SDIO_CMD_GO_IDLE_STATE_CMD0] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_GO_IDLE_STATE, SD_CARD_SDIO_RESP_TYPE_NONE, false, false, 0U),
        [SD_CARD_SDIO_CMD_ALL_SEND_CID_CMD2] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_ALL_SEND_CID, SD_CARD_SDIO_RESP_TYPE_R2, true, false, 4U),
        [SD_CARD_SDIO_CMD_SET_REL_ADDR_CMD3] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SET_REL_ADDR, SD_CARD_SDIO_RESP_TYPE_R6, true, true, 1U),
        [SD_CARD_SDIO_CMD_SELECT_DESELECT_CARD_CMD7] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SEL_DESEL_CARD, SD_CARD_SDIO_RESP_TYPE_R1B, true, true, 1U),
        [SD_CARD_SDIO_CMD_SEND_IF_COND_CMD8] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_HS_SEND_EXT_CSD, SD_CARD_SDIO_RESP_TYPE_R7, true, true, 1U),
        [SD_CARD_SDIO_CMD_SEND_CSD_CMD9] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SEND_CSD, SD_CARD_SDIO_RESP_TYPE_R2, true, false, 4U),
        [SD_CARD_SDIO_CMD_SEND_CID_CMD10] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SEND_CID, SD_CARD_SDIO_RESP_TYPE_R2, true, false, 4U),
        [SD_CARD_SDIO_CMD_STOP_TRANSMISSION_CMD12] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_STOP_TRANSMISSION, SD_CARD_SDIO_RESP_TYPE_R1B, true, true, 1U),
        [SD_CARD_SDIO_CMD_SEND_STATUS_CMD13] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SEND_STATUS, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_SEND_SD_STATUS_ACMD13] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SD_APP_STATUS, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_SET_BLOCKLEN_CMD16] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SET_BLOCKLEN, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_READ_SINGLE_BLOCK_CMD17] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_READ_SINGLE_BLOCK, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_READ_MULTI_BLOCK_CMD18] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_READ_MULT_BLOCK, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_WRITE_SINGLE_BLOCK_CMD24] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_WRITE_SINGLE_BLOCK, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_WRITE_MULTI_BLOCK_CMD25] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_WRITE_MULT_BLOCK, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_TAG_SECTOR_START_CMD32] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SD_ERASE_GRP_START, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_TAG_SECTOR_END_CMD33] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SD_ERASE_GRP_END, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_ERASE_CMD38] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_ERASE, SD_CARD_SDIO_RESP_TYPE_R1B, true, true, 1U),
        [SD_CARD_SDIO_CMD_SD_APP_OP_COND_ACMD41] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SD_APP_OP_COND, SD_CARD_SDIO_RESP_TYPE_R3, false, false, 1U),
        [SD_CARD_SDIO_CMD_LOCK_UNLOCK_CMD42] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_LOCK_UNLOCK, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_SEND_SCR_ACMD51] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_SD_APP_SEND_SCR, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_APP_CMD_CMD55] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_APP_CMD, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
        [SD_CARD_SDIO_CMD_SET_BUS_WIDTH_ACMD6] = SD_CARD_SDIO_CMD_ITEM(SD_CARD_SDIO_CMD_APP_SD_SET_BUSWIDTH, SD_CARD_SDIO_RESP_TYPE_R1, true, true, 1U),
    },
};

//------------------------------------------------------------------------------

/* Masks for Card Status R1 errors */
#define SD_CARD_STATUS_ADDR_OUT_OF_RANGE 0x80000000U
#define SD_CARD_STATUS_ADDR_MISALIGNED 0x40000000U
#define SD_CARD_STATUS_BLOCK_LEN_ERR 0x20000000U
#define SD_CARD_STATUS_ERASE_SEQ_ERR 0x10000000U
#define SD_CARD_STATUS_BAD_ERASE_PARAM 0x08000000U
#define SD_CARD_STATUS_WRITE_PROT_VIOLATION 0x04000000U
#define SD_CARD_STATUS_LOCK_UNLOCK_FAILED 0x01000000U
#define SD_CARD_STATUS_COM_CRC_FAILED 0x00800000U
#define SD_CARD_STATUS_ILLEGAL_CMD 0x00400000U
#define SD_CARD_STATUS_CARD_ECC_FAILED 0x00200000U
#define SD_CARD_STATUS_CC_ERROR 0x00100000U
#define SD_CARD_STATUS_GENERAL_UNKNOWN_ERROR 0x00080000U
#define SD_CARD_STATUS_STREAM_READ_UNDERRUN 0x00040000U
#define SD_CARD_STATUS_STREAM_WRITE_OVERRUN 0x00020000U
#define SD_CARD_STATUS_CID_CSD_OVERWRITE 0x00010000U
#define SD_CARD_STATUS_WP_ERASE_SKIP 0x00008000U
#define SD_CARD_STATUS_CARD_ECC_DISABLED 0x00004000U
#define SD_CARD_STATUS_ERASE_RESET 0x00002000U
#define SD_CARD_STATUS_AKE_SEQ_ERROR 0x00000008U
#define SD_CARD_STATUS_ERRORBITS 0xFDFFE008U
#define SD_CARD_STATUS_CARD_IS_LOCKED 0x02000000U
#define SD_CARD_STATUS_CURRENT_STATE_MASK 0x00001E00U
#define SD_CARD_STATUS_CURRENT_STATE_SHIFT 9U

/* Masks for R6 Response */

#define SDMMC_R6_GENERAL_UNKNOWN_ERROR 0x00002000U
#define SDMMC_R6_ILLEGAL_CMD 0x00004000U
#define SDMMC_R6_COM_CRC_FAILED 0x00008000U

//------------------------------------------------------------------------------

static enum sd_card_sdio_status cmd_send(struct sd_card_sdio_obj *obj, enum sd_card_sdio_cmd cmd, uint32_t arg, uint32_t *resp)
{
    uint32_t response[4] = {0};
    enum sd_card_sdio_status ret = obj->sdio_send_cmd(cmd, arg, response);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    enum sd_card_sdio_resp_type resp_type = ctx.commands[cmd].cmd_resp_type;

        if ((resp_type == SD_CARD_SDIO_RESP_TYPE_R1 || resp_type == SD_CARD_SDIO_RESP_TYPE_R1B) && (response[0] & SD_CARD_STATUS_ERRORBITS))
        return SD_CARD_SDIO_STATUS_CMD_RESP_ERR;

    if (resp_type == SD_CARD_SDIO_RESP_TYPE_R6 && (response[0] & (SDMMC_R6_GENERAL_UNKNOWN_ERROR | SDMMC_R6_ILLEGAL_CMD | SDMMC_R6_COM_CRC_FAILED)))
        return SD_CARD_SDIO_STATUS_CMD_RESP_ERR;

    if (resp && resp_type != SD_CARD_SDIO_RESP_TYPE_NONE)
    {
        resp[0] = response[0];
        if (resp_type == SD_CARD_SDIO_RESP_TYPE_R2)
        {
            resp[1] = response[1];
            resp[2] = response[2];
            resp[3] = response[3];
        }
    }

    return SD_CARD_SDIO_STATUS_OK;
}

static enum sd_card_sdio_status find_scr(struct sd_card_sdio_obj *obj, uint32_t *scr)
{
    /* Set Block Size To 8 Bytes */
    enum sd_card_sdio_status ret = cmd_send(obj, SD_CARD_SDIO_CMD_SET_BLOCKLEN_CMD16, 8U, NULL);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    /* Send CMD55 APP_CMD with argument as card's RCA */
    ret = cmd_send(obj, SD_CARD_SDIO_CMD_APP_CMD_CMD55, (uint32_t)((obj->info.rca) << 16U), NULL);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    ret = obj->sdio_config_data(8U);
    if (ret != SD_CARD_SDIO_STATUS_OK) return ret;

    /* Send ACMD51 SD_APP_SEND_SCR with argument as 0 */
    ret = cmd_send(obj, SD_CARD_SDIO_CMD_SEND_SCR_ACMD51, 0U, NULL);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    uint32_t tempscr[] = {0, 0};

    ret = obj->sdio_receive_data(tempscr);

    *scr = (((tempscr[1] & 0x000000FFU) << 24) | ((tempscr[1] & 0x0000FF00U) << 8) |
            ((tempscr[1] & 0x00FF0000U) >> 8) | ((tempscr[1] & 0xFF000000U) >> 24));
    scr++;
    *scr = (((tempscr[0] & 0x000000FFU) << 24) | ((tempscr[0] & 0x0000FF00U) << 8) |
            ((tempscr[0] & 0x00FF0000U) >> 8) | ((tempscr[0] & 0xFF000000U) >> 24));

    return ret;
}

static uint32_t config_wide_bus(struct sd_card_sdio_obj *obj, bool use_4b_mode)
{
    uint32_t scr[2U] = {0U, 0U};
    uint32_t bus_suppoort_mask = use_4b_mode ? 0b0100 : 0b0001;
    uint32_t acmd6_arg = use_4b_mode ? 2U : 0U;

    uint32_t status = 0;
    enum sd_card_sdio_status ret = cmd_send(obj, SD_CARD_SDIO_CMD_SEND_STATUS_CMD13, obj->info.rca << 16U, &status);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    if ((status & SD_CARD_STATUS_CARD_IS_LOCKED) == SD_CARD_STATUS_CARD_IS_LOCKED)
        return SD_CARD_SDIO_STATUS_CMD_RESP_ERR;

    /* Get SCR Register */
    ret = find_scr(obj, scr);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    struct sd_reg_scr *scr_reg = (struct sd_reg_scr *)&scr;

    obj->info.sd_card_spec_version = scr_reg->sd_specx << 6 | scr_reg->sd_spec4 << 5 | scr_reg->sd_spec3 << 4 | scr_reg->sd_spec; 

    /* If requested card supports wide bus operation */
    if ((scr_reg->sd_bus_widths & bus_suppoort_mask) == 0)
        return SD_CARD_SDIO_STATUS_CMD_RESP_ERR;

    /* Send CMD55 APP_CMD with argument as card's RCA.*/
    ret = cmd_send(obj, SD_CARD_SDIO_CMD_APP_CMD_CMD55, (uint32_t)(obj->info.rca << 16U), NULL);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    /* Send ACMD6 APP_CMD with argument as 2 for wide bus mode */
    ret = cmd_send(obj, SD_CARD_SDIO_CMD_SET_BUS_WIDTH_ACMD6, acmd6_arg, NULL);
    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    return SD_CARD_SDIO_STATUS_OK;
}

static enum sd_card_sdio_status read_blocks(struct sd_card_sdio_obj *obj, uint8_t *data, uint32_t block_addr, uint32_t block_count)
{
    enum sd_card_sdio_status ret;

    if ((block_addr + block_count) > (obj->info.capacity / SD_CARD_SDIO_SECTOR_SIZE))
        return SD_CARD_SDIO_STATUS_CMD_RESP_ERR;

    if (obj->info.sd_type != SD_CARD_SDIO_TYPE_SDHC_SDXC)
        block_addr *= 512U;

    ret = obj->sdio_config_block_read(data, block_count);

    if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    /* Read Blocks in DMA mode */
    return (block_count > 1U) ? cmd_send(obj, SD_CARD_SDIO_CMD_READ_MULTI_BLOCK_CMD18, block_addr, NULL) : cmd_send(obj, SD_CARD_SDIO_CMD_READ_SINGLE_BLOCK_CMD17, block_addr, NULL);
}

static enum sd_card_sdio_status write_blocks(struct sd_card_sdio_obj *obj, uint8_t *pData, uint32_t block_addr, uint32_t block_count)
{
    enum sd_card_sdio_status ret;

    if ((block_addr + block_count) > (obj->info.capacity / SD_CARD_SDIO_SECTOR_SIZE))
        return SD_CARD_SDIO_STATUS_CMD_RESP_ERR;

    if (obj->info.sd_type != SD_CARD_SDIO_TYPE_SDHC_SDXC)
        block_addr *= 512U;

    enum sd_card_sdio_cmd cmd = (block_count > 1U) ? SD_CARD_SDIO_CMD_WRITE_MULTI_BLOCK_CMD25 : SD_CARD_SDIO_CMD_WRITE_SINGLE_BLOCK_CMD24;
    ret = cmd_send(obj, cmd, block_addr, NULL);

     if (ret != SD_CARD_SDIO_STATUS_OK)
        return ret;

    return obj->sdio_config_block_write(pData, block_count);
}

//------------------------------------------------------------------------------

uint32_t sd_card_sdio_init(struct sd_card_sdio_obj *obj, struct sd_card_sdio_cfg *cfg, struct sd_card_sdio_info *info)
{
    if (!obj || !cfg || !cfg->sdio_init || !cfg->sdio_send_cmd ||
        !cfg->sdio_config_block_read || !cfg->sdio_config_block_write ||
        !cfg->sdio_config_data || !cfg->sdio_receive_data)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    obj->sdio_init = cfg->sdio_init;
    obj->sdio_send_cmd = cfg->sdio_send_cmd;
    obj->sdio_config_block_read = cfg->sdio_config_block_read;
    obj->sdio_config_block_write = cfg->sdio_config_block_write;
    obj->sdio_config_data = cfg->sdio_config_data;
    obj->sdio_receive_data = cfg->sdio_receive_data;
    obj->card_detect = cfg->card_detect;

    if (obj->sdio_init(false) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    /* SD power on */

    /* CMD0: GO_IDLE_STATE */
    if (cmd_send(obj, SD_CARD_SDIO_CMD_GO_IDLE_STATE_CMD0, 0U, NULL) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    /* CMD8: SEND_IF_COND: Command available only on V2.0 cards */
    if (cmd_send(obj, SD_CARD_SDIO_CMD_SEND_IF_COND_CMD8, 0x000001AAU, NULL) != SD_CARD_SDIO_STATUS_OK)
    {
        /* Card version: v1.x */
        /* CMD0: GO_IDLE_STATE */
        if (cmd_send(obj, SD_CARD_SDIO_CMD_GO_IDLE_STATE_CMD0, 0U, NULL) != SD_CARD_SDIO_STATUS_OK)
            return SD_CARD_SDIO_STATUS_INIT_ERR;
    }

    /* Send ACMD41 SD_APP_OP_COND */
    uint32_t count = 0U;
    uint32_t response = 0U;

    uint32_t voltage_mask = SD_CARD_SDIO_VOLTAGE_3_2_TO_3_3V << 15;
    uint32_t hi_capacity_mask = 1 << 30;
    uint32_t switch_to_1v8_mask = 1 << 24;

    while (count < SD_CARD_SDIO_MAX_VOLT_TRIAL)
    {
        /* SEND CMD55 APP_CMD with RCA as 0 */
        if (cmd_send(obj, SD_CARD_SDIO_CMD_APP_CMD_CMD55, 0, NULL) != SD_CARD_SDIO_STATUS_OK)
            return SD_CARD_SDIO_STATUS_INIT_ERR;

        /* Send CMD41 */
        if (cmd_send(obj, SD_CARD_SDIO_CMD_SD_APP_OP_COND_ACMD41, voltage_mask | hi_capacity_mask | switch_to_1v8_mask, &response) != SD_CARD_SDIO_STATUS_OK)
            return SD_CARD_SDIO_STATUS_INIT_ERR;

        /* Wait for card ready status bit */
        if (response >> 31U)
            break;

        count++;
    }

    if (count >= SD_CARD_SDIO_MAX_VOLT_TRIAL)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    struct sd_reg_ocr *ocr = (struct sd_reg_ocr*)&response;

    obj->info.sd_type = ocr->ccs ? SD_CARD_SDIO_TYPE_SDHC_SDXC : SD_CARD_SDIO_TYPE_SDSC;
    obj->info.voltage = ocr->accepted_voltage;

    /* SD Init */

    uint32_t cid[4] = {0};

    if (cmd_send(obj, SD_CARD_SDIO_CMD_ALL_SEND_CID_CMD2, 0U, cid) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;
    
    uint32_t cid_le[4] = {cid[3], cid[2], cid[1], cid[0]};

    struct sd_reg_cid *cid_reg = (struct sd_reg_cid *)cid_le;
    
    obj->info.manufacturer_id = cid_reg->mid;
    obj->info.product_name[0] = cid_reg->pnm[4];
    obj->info.product_name[1] = cid_reg->pnm[3];
    obj->info.product_name[2] = cid_reg->pnm[2];
    obj->info.product_name[3] = cid_reg->pnm[1];
    obj->info.product_name[4] = cid_reg->pnm[0];
    obj->info.product_name[5] = 0;
    obj->info.oem_id[0] = cid_reg->oid[1];
    obj->info.oem_id[1] = cid_reg->oid[0];
    obj->info.oem_id[2] = 0;

    /* Send CMD3 SET_REL_ADDR with argument as 0 - SD Card publishes its RCA. */
    uint32_t rca_response = 0;
    if (cmd_send(obj, SD_CARD_SDIO_CMD_SET_REL_ADDR_CMD3, 0U, &rca_response) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    obj->info.rca = (uint16_t)(rca_response >> 16U);

    uint32_t csd[4] = {0};

    if (cmd_send(obj, SD_CARD_SDIO_CMD_SEND_CSD_CMD9, (uint32_t)(obj->info.rca << 16U), csd) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    uint32_t csd_le[4] = {csd[3], csd[2], csd[1], csd[0]};

    struct sd_reg_csd_v_1_0 *csd_reg = (struct sd_reg_csd_v_1_0*)csd_le ;

    if (csd_reg->csd_structure == 0) /* CSD v1.0 */
    {
        struct sd_reg_csd_v_1_0 *csd_reg_v_1_0 = (struct sd_reg_csd_v_1_0 *)csd_reg;

        uint32_t mult = 1 << (csd_reg_v_1_0->c_size_mult + 2);
        uint32_t block_number = (csd_reg_v_1_0->c_size + 1) * mult;

        obj->info.read_write_block_size = 1 << csd_reg_v_1_0->read_bl_len;
        obj->info.erase_sector_size = ((uint32_t)csd_reg_v_1_0->sector_size + 1) * obj->info.read_write_block_size;
        obj->info.capacity = (uint64_t)block_number * obj->info.read_write_block_size;
        obj->info.command_class = csd_reg_v_1_0->ccc;
    }
    else if (csd_reg->csd_structure == 1) /* CSD v2.0 */
    {
        struct sd_reg_csd_v_2_0 *csd_reg_v_2_0 = (struct sd_reg_csd_v_2_0 *)csd_reg;

        obj->info.read_write_block_size = 1 << csd_reg_v_2_0->read_bl_len;
        obj->info.erase_sector_size = ((uint32_t)csd_reg_v_2_0->sector_size + 1) * obj->info.read_write_block_size;
        obj->info.capacity = ((uint64_t)csd_reg_v_2_0->c_size + 1) * obj->info.read_write_block_size * 1024;
        obj->info.command_class = csd_reg_v_2_0->ccc;
    }
    else
    {
        return SD_CARD_SDIO_STATUS_NOT_SD_CARD;
    }

    if (cmd_send(obj, SD_CARD_SDIO_CMD_SELECT_DESELECT_CARD_CMD7, (uint32_t)(obj->info.rca << 16U), NULL) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    if (cmd_send(obj, SD_CARD_SDIO_CMD_SET_BLOCKLEN_CMD16, SD_CARD_SDIO_SECTOR_SIZE, NULL) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;
        
    /* Enable wide operation */
    if (config_wide_bus(obj, cfg->bus_width_4b) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    if (obj->sdio_init(cfg->bus_width_4b) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    /* Set Block Size for Card */
    if (cmd_send(obj, SD_CARD_SDIO_CMD_SET_BLOCKLEN_CMD16, SD_CARD_SDIO_SECTOR_SIZE, NULL) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    if (sd_card_sdio_get_card_state(obj) != SD_CARD_SDIO_CARD_STATE_TRANSFER)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    if (info)
        *info = obj->info;

    return SD_CARD_SDIO_STATUS_OK;
}

bool sd_card_sdio_get_cmd_item(enum sd_card_sdio_cmd cmd, struct sd_card_sdio_cmd_item *item)
{
    if (!item || (unsigned int)cmd >= SD_CARD_SDIO_CMD_MAX)
        return false;
    
    *item = ctx.commands[cmd];
    return true;
}

enum sd_card_sdio_card_state sd_card_sdio_get_card_state(struct sd_card_sdio_obj *obj)
{
    if (!obj)
        return SD_CARD_SDIO_CARD_STATE_ERROR;

    uint32_t resp1 = 0;
    if (cmd_send(obj, SD_CARD_SDIO_CMD_SEND_STATUS_CMD13, obj->info.rca << 16, &resp1) != SD_CARD_SDIO_STATUS_OK)
        return SD_CARD_SDIO_CARD_STATE_ERROR;

    return (enum sd_card_sdio_card_state)((resp1 & SD_CARD_STATUS_CURRENT_STATE_MASK) >> SD_CARD_STATUS_CURRENT_STATE_SHIFT);
}

enum sd_card_sdio_status sd_card_sdio_write_block(struct sd_card_sdio_obj *obj, uint8_t *data, uint32_t block_addr, uint32_t block_cnt)
{
    if (!obj || !data || block_cnt == 0)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    ctx.transfer_write_finished = false;
    ctx.transfer_error = false;

    if (write_blocks(obj, (uint8_t *)data, (uint32_t)(block_addr), block_cnt) != SD_CARD_SDIO_STATUS_OK)
		return SD_CARD_SDIO_STATUS_INIT_ERR;

    while (!ctx.transfer_write_finished  && !ctx.transfer_error) {}  /* wait for the Write operation to complete */

    if (block_cnt > 1 || ctx.transfer_error)
        cmd_send(obj, SD_CARD_SDIO_CMD_STOP_TRANSMISSION_CMD12, 0U, NULL);

    /* Wait until the Write operation is finished */
	while (sd_card_sdio_get_card_state(obj) != SD_CARD_SDIO_CARD_STATE_TRANSFER) {}

    return ctx.transfer_error ? SD_CARD_SDIO_STATUS_CMD_RESP_ERR : SD_CARD_SDIO_STATUS_OK;
}

enum sd_card_sdio_status sd_card_sdio_read_block(struct sd_card_sdio_obj *obj, uint8_t *data, uint32_t block_addr, uint32_t block_cnt)
{
    if (!obj || !data || block_cnt == 0)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    ctx.transfer_read_finished = false;
    ctx.transfer_error = false;

    if (read_blocks(obj, (uint8_t *)data, (uint32_t)(block_addr), block_cnt) != SD_CARD_SDIO_STATUS_OK)
		return SD_CARD_SDIO_STATUS_INIT_ERR;

    while (!ctx.transfer_read_finished  && !ctx.transfer_error) {}  /* wait for the Read operation to complete */

    if (block_cnt > 1 || ctx.transfer_error)
        cmd_send(obj, SD_CARD_SDIO_CMD_STOP_TRANSMISSION_CMD12, 0U, NULL);

    /* Wait until the Write operation is finished */
	while (sd_card_sdio_get_card_state(obj) != SD_CARD_SDIO_CARD_STATE_TRANSFER) {}

    return ctx.transfer_error ? SD_CARD_SDIO_STATUS_CMD_RESP_ERR : SD_CARD_SDIO_STATUS_OK;
}

void sd_card_sdio_notify_transfer_cplt(bool read, bool success)
{
    if (!success)
        ctx.transfer_error = true;
    else if (read)
        ctx.transfer_read_finished = true;
    else
        ctx.transfer_write_finished = true;
}

enum sd_card_sdio_status sd_card_sdio_deinit(struct sd_card_sdio_obj *obj)
{
    if (!obj)
        return SD_CARD_SDIO_STATUS_INIT_ERR;

    memset(obj, 0x00, sizeof(*obj));

    return true;
}

//------------------------------------------------------------------------------

bool sd_card_sdio_is_inserted(struct sd_card_sdio_obj *obj)
{
    if (!obj || !obj->card_detect)
        return false;

    return !obj->card_detect();
}

//------------------------------------------------------------------------------
