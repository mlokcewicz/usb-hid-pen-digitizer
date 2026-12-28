//------------------------------------------------------------------------------

/// @file sdio.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef SDIO_H_
#define SDIO_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

#include <stm32f4xx.h>

//------------------------------------------------------------------------------

enum sdio_result
{
    SDIO_RES_OK = 0x00000000U,
    SDIO_RES_ERR_CMD_CRC_FAIL = 0x00000001U,
    SDIO_RES_ERR_DATA_CRC_FAIL = 0x00000002U,
    SDIO_RES_ERR_CMD_RSP_TIMEOUT = 0x00000004U,
    SDIO_RES_ERR_DATA_TIMEOUT = 0x00000008U,
    SDIO_RES_ERR_TX_UNDERRUN = 0x00000010U,
    SDIO_RES_ERR_RX_OVERRUN = 0x00000020U,
    SDIO_RES_ERR_ADDR_MISALIGNED = 0x00000040U,
    SDIO_RES_ERR_BLOCK_LEN_ERR = 0x00000080U,
    SDIO_RES_ERR_ERASE_SEQ_ERR = 0x00000100U,
    SDIO_RES_ERR_BAD_ERASE_PARAM = 0x00000200U,
    SDIO_RES_ERR_WRITE_PROT_VIOLATION = 0x00000400U,
    SDIO_RES_ERR_LOCK_UNLOCK_FAILED = 0x00000800U,
    SDIO_RES_ERR_COM_CRC_FAILED = 0x00001000U,
    SDIO_RES_ERR_ILLEGAL_CMD = 0x00002000U,
    SDIO_RES_ERR_CARD_ECC_FAILED = 0x00004000U,
    SDIO_RES_ERR_CC_ERR = 0x00008000U,
    SDIO_RES_ERR_GENERAL_UNKNOWN_ERR = 0x00010000U,
    SDIO_RES_ERR_STREAM_READ_UNDERRUN = 0x00020000U,
    SDIO_RES_ERR_STREAM_WRITE_OVERRUN = 0x00040000U,
    SDIO_RES_ERR_CID_CSD_OVERWRITE = 0x00080000U,
    SDIO_RES_ERR_WP_ERASE_SKIP = 0x00100000U,
    SDIO_RES_ERR_CARD_ECC_DISABLED = 0x00200000U,
    SDIO_RES_ERR_ERASE_RESET = 0x00400000U,
    SDIO_RES_ERR_AKE_SEQ_ERR = 0x00800000U,
    SDIO_RES_ERR_INVALID_VOLTRANGE = 0x01000000U,
    SDIO_RES_ERR_ADDR_OUT_OF_RANGE = 0x02000000U,
    SDIO_RES_ERR_REQUEST_NOT_APPLICABLE = 0x04000000U,
    SDIO_RES_ERR_INVALID_PARAMETER = 0x08000000U,
    SDIO_RES_ERR_UNSUPPORTED_FEATURE = 0x10000000U,
    SDIO_RES_ERR_BUSY = 0x20000000U,
    SDIO_RES_ERR_DMA = 0x40000000U,
    SDIO_RES_ERR_TIMEOUT = 0x80000000U,
};

enum sdio_cmd_resp_type
{
    SDIO_CMD_RESP_TYPE_NO = 0x00000000U,
    SDIO_CMD_RESP_TYPE_SHORT = SDIO_CMD_WAITRESP_0,
    SDIO_CMD_RESP_TYPE_LONG = SDIO_CMD_WAITRESP,
};

enum sdio_cmd_wait_for_irq
{
    SDIO_CMD_WAIT_FOR_IRQ_NO = 0x00000000U,
    SDIO_CMD_WAIT_FOR_IRQ_IT = SDIO_CMD_WAITINT,
    SDIO_CMD_WAIT_FOR_IRQ_PEND = SDIO_CMD_WAITPEND,
};

enum sdio_cmd_cpsm
{
    SDIO_CMD_CPSM_DISABLE = 0x00000000U,
    SDIO_CMD_CPSM_ENABLE = SDIO_CMD_CPSMEN
};

enum sdio_resp_word_idx
{
    SDIO_RESP_WORD_IDX1 = 0x00000000U,
    SDIO_RESP_WORD_IDX2 = 0x00000004U,
    SDIO_RESP_WORD_IDX3 = 0x00000008U,
    SDIO_RESP_WORD_IDX4 = 0x0000000CU,
};

enum sdio_data_block_size
{
    SDIO_DATA_BLOCK_SIZE_1B = 0x00000000U,
    SDIO_DATA_BLOCK_SIZE_2B = SDIO_DCTRL_DBLOCKSIZE_0,
    SDIO_DATA_BLOCK_SIZE_4B = SDIO_DCTRL_DBLOCKSIZE_1,
    SDIO_DATA_BLOCK_SIZE_8B = (SDIO_DCTRL_DBLOCKSIZE_0 | SDIO_DCTRL_DBLOCKSIZE_1),
    SDIO_DATA_BLOCK_SIZE_16B = SDIO_DCTRL_DBLOCKSIZE_2,
    SDIO_DATA_BLOCK_SIZE_32B = (SDIO_DCTRL_DBLOCKSIZE_0 | SDIO_DCTRL_DBLOCKSIZE_2),
    SDIO_DATA_BLOCK_SIZE_64B = (SDIO_DCTRL_DBLOCKSIZE_1 | SDIO_DCTRL_DBLOCKSIZE_2),
    SDIO_DATA_BLOCK_SIZE_128B = (SDIO_DCTRL_DBLOCKSIZE_0 | SDIO_DCTRL_DBLOCKSIZE_1 | SDIO_DCTRL_DBLOCKSIZE_2),
    SDIO_DATA_BLOCK_SIZE_256B = SDIO_DCTRL_DBLOCKSIZE_3,
    SDIO_DATA_BLOCK_SIZE_512B = (SDIO_DCTRL_DBLOCKSIZE_0 | SDIO_DCTRL_DBLOCKSIZE_3),
    SDIO_DATA_BLOCK_SIZE_1024B = (SDIO_DCTRL_DBLOCKSIZE_1 | SDIO_DCTRL_DBLOCKSIZE_3),
    SDIO_DATA_BLOCK_SIZE_2048B = (SDIO_DCTRL_DBLOCKSIZE_0 | SDIO_DCTRL_DBLOCKSIZE_1 | SDIO_DCTRL_DBLOCKSIZE_3),
    SDIO_DATA_BLOCK_SIZE_4096B = (SDIO_DCTRL_DBLOCKSIZE_2 | SDIO_DCTRL_DBLOCKSIZE_3),
    SDIO_DATA_BLOCK_SIZE_8192B = (SDIO_DCTRL_DBLOCKSIZE_0 | SDIO_DCTRL_DBLOCKSIZE_2 | SDIO_DCTRL_DBLOCKSIZE_3),
    SDIO_DATA_BLOCK_SIZE_16384B = (SDIO_DCTRL_DBLOCKSIZE_1 | SDIO_DCTRL_DBLOCKSIZE_2 | SDIO_DCTRL_DBLOCKSIZE_3),
};

enum sdio_data_transfer_dir
{
    SDIO_DATA_TRANSFER_DIR_TO_CARD = 0x00000000U,
    SDIO_DATA_TRANSFER_DIR_TO_SDIO = SDIO_DCTRL_DTDIR,
};

enum sdio_data_transfer_mode
{
    SDIO_DATA_TRANSFER_MODE_BLOCK = 0x00000000U,
    SDIO_DATA_TRANSFER_MODE_STREAM = SDIO_DCTRL_DTMODE,
};

enum sdio_data_dpsm
{
    SDIO_DATA_DPSM_DISABLE = 0x00000000U,
    SDIO_DATA_DPSM_ENABLE = SDIO_DCTRL_DTEN,
};

enum sdio_transfer_res
{
    SDIO_TRANSFER_RES_TX_OK,
    SDIO_TRANSFER_RES_RX_OK,
    SDIO_TRANSFER_RES_ERR,
};

//------------------------------------------------------------------------------

typedef bool (*sdio_io_init_cb)(void);
typedef uint32_t (*sdio_get_tick_cb)(void);
typedef void (*sdio_transfer_cplt_cb)(enum sdio_transfer_res res);
typedef bool (*sdio_dma_start_cb)(uint32_t mem_addr, uint32_t periph_addr, bool mem_to_periph, uint32_t block_cnt, void(*tc_cb)(void));

//------------------------------------------------------------------------------

struct sdio_cfg
{
    bool hw_flow_control_en;
    bool ck_on_rising_edge;
    bool bus_width_4b;
    bool clk_div_bypass;
    uint32_t clk_always_en;
    uint32_t clk_en;
    uint8_t clk_div;
    uint8_t irq_priority;
    sdio_io_init_cb io_init_cb;
    sdio_get_tick_cb get_tick_cb;
    sdio_transfer_cplt_cb transfer_cplt_cb;
    sdio_dma_start_cb dma_start_cb;
};

struct sdio_cmd
{
    uint32_t arg;
    uint32_t cmd_idx;
    enum sdio_cmd_resp_type resp_type;
    enum sdio_cmd_wait_for_irq wait_for_irq;
    enum sdio_cmd_cpsm cmd_path_state_machine;
};

struct sdio_data_cfg
{
    uint32_t data_timeout;
    uint32_t data_length;
    enum sdio_data_block_size data_block_size;
    enum sdio_data_transfer_dir data_dir;
    enum sdio_data_transfer_mode data_mode;
    enum sdio_data_dpsm dpsm;
};

//------------------------------------------------------------------------------

/// @brief Configures SDIO clocks, GPIOs, interrupts and DMA
/// @param cfg SDIO peripheral configuration
/// @return SDIO_RES_OK on success or an SD data transfer error code
enum sdio_result sdio_init(struct sdio_cfg *cfg);

/// @brief Configures the SDIO command path without waiting for completion
/// @param cmd command argument, index, response type and command path configuration
void sdio_send_cmd(struct sdio_cmd *cmd);

/// @brief Waits for a command without a response to be sent and clears command flags on success
/// @param timeout software polling timeout in milliseconds
/// @return SDIO_RES_OK on completion or SDIO_RES_ERR_TIMEOUT if the wait expires
enum sdio_result sdio_wait_for_cmd_no_resp(uint32_t timeout);

/// @brief Waits for a command response and clears command flags before returning
/// @param timeout software polling timeout in milliseconds
/// @param check_crc true to report response CRC errors, false to ignore them
/// @return SDIO_RES_OK on completion, SDIO_RES_ERR_TIMEOUT on polling timeout,
/// SDIO_RES_ERR_CMD_RSP_TIMEOUT on hardware response timeout or SDIO_RES_ERR_CMD_CRC_FAIL on CRC failure
enum sdio_result sdio_wait_for_cmd_resp(uint32_t timeout, bool check_crc);

/// @brief Reads a raw 32-bit word from the SDIO command response registers
/// @param idx response word selector from SDIO_RESP_WORD_IDX1 to SDIO_RESP_WORD_IDX4
/// @return contents of the selected response register
uint32_t sdio_get_cmd_resp(enum sdio_resp_word_idx idx);

/// @brief Reads the command index reported in the received response
/// @return contents of the SDIO RESPCMD register
uint32_t sdio_get_cmd_resp_idx(void);

/// @brief Configures the SDIO data path and enables it if requested by dpsm
/// @param data data timeout, length, block size, direction and data path configuration
void sdio_config_data(struct sdio_data_cfg *data);

/// @brief Receives data from the SDIO FIFO in polling mode
/// @param data output buffer for raw FIFO words, sized for the configured transfer length
/// @return SDIO_RES_OK on success or an SD data transfer error code
enum sdio_result sdio_receive_data(uint32_t *data);

/// @brief Starts an asynchronous SDIO block transmission using DMA
/// @param data input buffer containing the blocks to transmit
/// @param block_count number of 512-byte blocks to transmit
/// @return SDIO_RES_OK if the transfer was started or SDIO_RES_ERR_DMA on DMA setup failure
enum sdio_result sdio_block_write_start(uint8_t *data, uint32_t block_count);

/// @brief Prepares an asynchronous SDIO block reception using DMA
/// @param data output buffer for the received blocks
/// @param block_count number of 512-byte blocks to receive
/// @return SDIO_RES_OK if the receiver was prepared or SDIO_RES_ERR_DMA on DMA setup failure
enum sdio_result sdio_block_read_start(uint8_t *data, uint32_t block_count);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* SDIO_H_ */

//------------------------------------------------------------------------------
