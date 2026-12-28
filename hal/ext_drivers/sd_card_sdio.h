//------------------------------------------------------------------------------

/// @file sd_card_sdio.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef SD_CARD_SDIO_H_
#define SD_CARD_SDIO_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

#define SD_CARD_SDIO_SECTOR_SIZE 512

//------------------------------------------------------------------------------

typedef bool (*sd_card_sdio_get_detect_pin_state_cb)(void);

//------------------------------------------------------------------------------

enum sd_card_sdio_status
{
    SD_CARD_SDIO_STATUS_OK = 0,           
    SD_CARD_SDIO_STATUS_INIT_ERR,  
    SD_CARD_SDIO_STATUS_INIT_TIMEOUT,     
    SD_CARD_SDIO_STATUS_NOT_SD_CARD,     
    SD_CARD_SDIO_STATUS_CMD_RESP_ERR,         
    SD_CARD_SDIO_STATUS_TIMEOUT,         
    SD_CARD_SDIO_STATUS_CRC_ERR,        
    SD_CARD_SDIO_STATUS_DATA_REJECTED,    
    SD_CARD_SDIO_STATUS_ERASE_TIMEOUT,
};

enum sd_card_sdio_cmd
{
    SD_CARD_SDIO_CMD_GO_IDLE_STATE_CMD0,
    SD_CARD_SDIO_CMD_ALL_SEND_CID_CMD2,
    SD_CARD_SDIO_CMD_SET_REL_ADDR_CMD3,
    SD_CARD_SDIO_CMD_SELECT_DESELECT_CARD_CMD7,
    SD_CARD_SDIO_CMD_SEND_IF_COND_CMD8,
    SD_CARD_SDIO_CMD_SEND_CSD_CMD9,
    SD_CARD_SDIO_CMD_SEND_CID_CMD10,
    SD_CARD_SDIO_CMD_STOP_TRANSMISSION_CMD12,
    SD_CARD_SDIO_CMD_SEND_STATUS_CMD13,
    SD_CARD_SDIO_CMD_SEND_SD_STATUS_ACMD13,
    SD_CARD_SDIO_CMD_SET_BLOCKLEN_CMD16,
    SD_CARD_SDIO_CMD_READ_SINGLE_BLOCK_CMD17,
    SD_CARD_SDIO_CMD_READ_MULTI_BLOCK_CMD18,
    SD_CARD_SDIO_CMD_WRITE_SINGLE_BLOCK_CMD24,
    SD_CARD_SDIO_CMD_WRITE_MULTI_BLOCK_CMD25,
    SD_CARD_SDIO_CMD_TAG_SECTOR_START_CMD32,
    SD_CARD_SDIO_CMD_TAG_SECTOR_END_CMD33,
    SD_CARD_SDIO_CMD_ERASE_CMD38,
    SD_CARD_SDIO_CMD_SD_APP_OP_COND_ACMD41,
    SD_CARD_SDIO_CMD_LOCK_UNLOCK_CMD42,
    SD_CARD_SDIO_CMD_SEND_SCR_ACMD51,
    SD_CARD_SDIO_CMD_APP_CMD_CMD55,
    SD_CARD_SDIO_CMD_SET_BUS_WIDTH_ACMD6,
    SD_CARD_SDIO_CMD_MAX,
};

enum sd_card_sdio_resp_type
{
    SD_CARD_SDIO_RESP_TYPE_NONE,
    SD_CARD_SDIO_RESP_TYPE_R1,
    SD_CARD_SDIO_RESP_TYPE_R1B,
    SD_CARD_SDIO_RESP_TYPE_R2,
    SD_CARD_SDIO_RESP_TYPE_R3,
    SD_CARD_SDIO_RESP_TYPE_R6,
    SD_CARD_SDIO_RESP_TYPE_R7,
};

enum sd_card_sdio_card_state
{
    SD_CARD_SDIO_CARD_STATE_IDLE = 0U,
    SD_CARD_SDIO_CARD_STATE_READY = 1U,
    SD_CARD_SDIO_CARD_STATE_IDENTIFICATION = 2U,
    SD_CARD_SDIO_CARD_STATE_STANDBY = 3U,
    SD_CARD_SDIO_CARD_STATE_TRANSFER = 4U,
    SD_CARD_SDIO_CARD_STATE_SENDING = 5U,
    SD_CARD_SDIO_CARD_STATE_RECEIVING = 6U,
    SD_CARD_SDIO_CARD_STATE_PROGRAMMING = 7U,
    SD_CARD_SDIO_CARD_STATE_DISCONNECTED = 8U,
    SD_CARD_SDIO_CARD_STATE_ERROR = 0xFFU,
};

enum sd_card_sdio_type
{
    SD_CARD_SDIO_TYPE_SDSC = 0,
    SD_CARD_SDIO_TYPE_SDHC_SDXC,
};

enum sd_card_sdio_spec_version
{
    SD_CARD_SDIO_SPEC_VER_1_0_1_0_1 = 0b0000000000,
    SD_CARD_SDIO_SPEC_VER_1_10 = 0b0000000001,
    SD_CARD_SDIO_SPEC_VER_2_00 = 0b0000000010,
    SD_CARD_SDIO_SPEC_VER_3_0X = 0b0000010010,
    SD_CARD_SDIO_SPEC_VER_4_XX = 0b0000110010,
    SD_CARD_SDIO_SPEC_VER_5_XX = 0b0001110010,
    SD_CARD_SDIO_SPEC_VER_5_XX2 = 0b0001010010,
    SD_CARD_SDIO_SPEC_VER_6_XX = 0b0010110010,
    SD_CARD_SDIO_SPEC_VER_6_XX2 = 0b0010010010,
    SD_CARD_SDIO_SPEC_VER_7_XX = 0b0011110010,
    SD_CARD_SDIO_SPEC_VER_7_XX2 = 0b0011010010,
    SD_CARD_SDIO_SPEC_VER_8_XX = 0b0100110010,
    SD_CARD_SDIO_SPEC_VER_8_XX2 = 0b0100010010,
    SD_CARD_SDIO_SPEC_VER_9_XX = 0b0101110010,
    SD_CARD_SDIO_SPEC_VER_9_XX2 = 0b0101010010,
};

enum sd_card_sdio_command_class
{
    SD_CARD_SDIO_COMMAND_CLASS_0 = 0,
    SD_CARD_SDIO_COMMAND_CLASS_1 = 1 << 0,
    SD_CARD_SDIO_COMMAND_CLASS_2 = 1 << 1,
    SD_CARD_SDIO_COMMAND_CLASS_3 = 1 << 2,
    SD_CARD_SDIO_COMMAND_CLASS_4 = 1 << 3,
    SD_CARD_SDIO_COMMAND_CLASS_5 = 1 << 4,
    SD_CARD_SDIO_COMMAND_CLASS_6 = 1 << 5,
    SD_CARD_SDIO_COMMAND_CLASS_7 = 1 << 6,
    SD_CARD_SDIO_COMMAND_CLASS_8 = 1 << 7,
    SD_CARD_SDIO_COMMAND_CLASS_9 = 1 << 8,
    SD_CARD_SDIO_COMMAND_CLASS_10 = 1 << 9,
    SD_CARD_SDIO_COMMAND_CLASS_11 = 1 << 10,
};

enum sd_card_sdio_voltage 
{
    SD_CARD_SDIO_VOLTAGE_2_7_TO_2_8V = 1 << 0,
    SD_CARD_SDIO_VOLTAGE_2_8_TO_2_9V = 1 << 1,
    SD_CARD_SDIO_VOLTAGE_2_9_TO_3_0V = 1 << 2,
    SD_CARD_SDIO_VOLTAGE_3_0_TO_3_1V = 1 << 3,
    SD_CARD_SDIO_VOLTAGE_3_1_TO_3_2V = 1 << 4,
    SD_CARD_SDIO_VOLTAGE_3_2_TO_3_3V = 1 << 5,
    SD_CARD_SDIO_VOLTAGE_3_3_TO_3_4V = 1 << 6,
    SD_CARD_SDIO_VOLTAGE_3_4_TO_3_5V = 1 << 7,
    SD_CARD_SDIO_VOLTAGE_3_5_TO_3_6V = 1 << 8,
};

//------------------------------------------------------------------------------

typedef enum sd_card_sdio_status (*sd_card_sdio_init_cb)(bool bus_width_4b);
typedef enum sd_card_sdio_status (*sd_card_sdio_send_cmd_cb)(enum sd_card_sdio_cmd cmd, uint32_t arg, uint32_t *response);
typedef enum sd_card_sdio_status (*sd_card_sdio_config_block_read_cb)(uint8_t *data, uint32_t block_count);
typedef enum sd_card_sdio_status (*sd_card_sdio_config_block_write_cb)(uint8_t *data, uint32_t block_count);
typedef enum sd_card_sdio_status (*sd_card_sdio_config_data_cb)(uint32_t length);
typedef enum sd_card_sdio_status (*sd_card_sdio_receive_data_cb)(uint32_t *data);

//------------------------------------------------------------------------------

struct sd_card_sdio_info
{
    enum sd_card_sdio_type sd_type;
    enum sd_card_sdio_spec_version sd_card_spec_version;
    enum sd_card_sdio_command_class command_class; 
    enum sd_card_sdio_voltage voltage;
    uint8_t manufacturer_id;
    char product_name[6];
    char oem_id[3];
    uint64_t capacity;
    uint16_t read_write_block_size;
    uint32_t erase_sector_size;
    uint16_t rca;
};

struct sd_card_sdio_cmd_item
{
    uint8_t idx;
    bool check_crc;
    bool check_idx;
    uint8_t resp_words;
    enum sd_card_sdio_resp_type cmd_resp_type;
};

struct sd_card_sdio_cfg
{
    sd_card_sdio_init_cb sdio_init;
    sd_card_sdio_send_cmd_cb sdio_send_cmd;
    sd_card_sdio_config_block_read_cb sdio_config_block_read;
    sd_card_sdio_config_block_write_cb sdio_config_block_write;
    sd_card_sdio_config_data_cb sdio_config_data;
    sd_card_sdio_receive_data_cb sdio_receive_data;
    
    sd_card_sdio_get_detect_pin_state_cb card_detect;
    
    bool bus_width_4b;
};

struct sd_card_sdio_obj
{
    sd_card_sdio_init_cb sdio_init;
    sd_card_sdio_send_cmd_cb sdio_send_cmd;
    sd_card_sdio_config_block_read_cb sdio_config_block_read;
    sd_card_sdio_config_block_write_cb sdio_config_block_write;
    sd_card_sdio_config_data_cb sdio_config_data;
    sd_card_sdio_receive_data_cb sdio_receive_data;

    sd_card_sdio_get_detect_pin_state_cb card_detect;

    struct sd_card_sdio_info info;
};

//------------------------------------------------------------------------------

/// @brief Initializes SD card, gather necessary information and sets block size to 512B for SDSC cards and register callbacks for given SD card object
/// @note This driver works with SD, SDHC and SDXC cards
/// @note Function checks for 2.7 - 3.6 voltage range, data lines (MISO) have to be pulled up
/// @param obj SD card object
/// @param cfg SD card configuration
/// @param info SD card info structure
/// @return operation status
uint32_t sd_card_sdio_init(struct sd_card_sdio_obj *obj, struct sd_card_sdio_cfg *cfg, struct sd_card_sdio_info *info);

/// @brief Copies the command index and response type for the selected command
/// @param cmd command selector
/// @param item output command item
/// @return true on success, false if the selector is invalid or item is NULL
bool sd_card_sdio_get_cmd_item(enum sd_card_sdio_cmd cmd, struct sd_card_sdio_cmd_item *item);

/// @brief Reads the current card state from the CMD13 Card Status response
/// @param obj initialized SD card object containing the card's RCA
/// @return current card state or SD_CARD_SDIO_CARD_STATE_ERROR if the status command fails
enum sd_card_sdio_card_state sd_card_sdio_get_card_state(struct sd_card_sdio_obj *obj);

/// @brief Writes single or multiple blocks to given SD card
/// @param obj SD card object
/// @param data data to write pointer
/// @param block_addr physical block address in block unit (block number)
/// @param block_cnt block count to write
/// @return operation status
enum sd_card_sdio_status sd_card_sdio_write_block(struct sd_card_sdio_obj *obj, uint8_t *data, uint32_t block_addr, uint32_t block_cnt);

/// @brief Reads single or multiple blocks to given SD card
/// @param obj SD card object
/// @param data data to read pointer
/// @param block_addr physical block address in block unit (block number)
/// @param block_cnt block count to read
/// @return operation status
enum sd_card_sdio_status sd_card_sdio_read_block(struct sd_card_sdio_obj *obj, uint8_t *data, uint32_t block_addr, uint32_t block_cnt);

/// @brief Notifies the card driver of asynchronous transfer completion or failure
/// @param read true for reception, false for transmission
/// @param success true on completion, false on failure
void sd_card_sdio_notify_transfer_cplt(bool read, bool success);

/// @brief Resets given SD card object
/// @param obj SD card object
/// @return operation status
enum sd_card_sdio_status sd_card_sdio_deinit(struct sd_card_sdio_obj *obj);

//------------------------------------------------------------------------------

/// @brief Gets insetion state
/// @note Card inserted pin has to be pulled in, logic is inverted
/// @param obj SD card object
/// @return true if card is inserted, otherwise false
bool sd_card_sdio_is_inserted(struct sd_card_sdio_obj *obj);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* SD_CARD_SDIO_H_ */

//------------------------------------------------------------------------------
