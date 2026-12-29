//------------------------------------------------------------------------------

/// @file stmpe811.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef STMPE811_H_
#define STMPE811_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

#define STMPE811_I2C_ADDR 0x82

//------------------------------------------------------------------------------

typedef bool (*stmpe811_io_init_cb)(void);
typedef bool (*stmpe811_io_write_cb)(uint8_t reg, uint8_t *data, uint32_t len);
typedef bool (*stmpe811_io_read_cb)(uint8_t reg, uint8_t *data, uint32_t len);

//------------------------------------------------------------------------------

enum stmpe811_tracking_idx
{
    STMPE811_TI_NONE = 0,
    STMPE811_TI_4,
    STMPE811_TI_8,
    STMPE811_TI_16,
    STMPE811_TI_32,
    STMPE811_TI_64,
    STMPE811_TI_92,
    STMPE811_TI_127,
};

enum stmpe811_average_ctrl
{
    STMPE811_AC_1_SAMPLE = 0,
    STMPE811_AC_2_SAMPLES,
    STMPE811_AC_4_SAMPLES,
    STMPE811_AC_8_SAMPLES,
};

enum stmpe811_touch_det_delay
{
    STMPE811_TDD_10US = 0,
    STMPE811_TDD_50US,
    STMPE811_TDD_100US,
    STMPE811_TDD_500US,
    STMPE811_TDD_1MS,
    STMPE811_TDD_5MS,
    STMPE811_TDD_10MS,
    STMPE811_TDD_50MS,
};

enum stmpe811_settling_time
{   
    STMPE811_ST_10US = 0,
    STMPE811_ST_100US,
    STMPE811_ST_500US,
    STMPE811_ST_1MS,
    STMPE811_ST_5MS,
    STMPE811_ST_10MS,
    STMPE811_ST_50MS,
    STMPE811_ST_100MS,
};

//------------------------------------------------------------------------------

struct stmpe811_obj
{
    stmpe811_io_write_cb io_write;
    stmpe811_io_read_cb io_read;
};

struct stmpe811_cfg
{
    stmpe811_io_init_cb io_init;
    stmpe811_io_write_cb io_write;
    stmpe811_io_read_cb io_read;

    uint8_t fifo_threshold;
    enum stmpe811_tracking_idx tracking_idx;
    enum stmpe811_average_ctrl average_ctrl;
    enum stmpe811_touch_det_delay touch_detect_delay;
    enum stmpe811_settling_time settling_time;

    bool irq_en;
    bool irq_edge_mode;
    bool irq_rising_edge_hi_level;
};

//------------------------------------------------------------------------------

/// @brief Initializes and configures touch panel controller
/// @param obj given touch panel controller object
/// @param cfg given touch panel controller configuration
/// @return true if initialized correctly, otherwise false
bool stmpe811_init(struct stmpe811_obj *obj, struct stmpe811_cfg *cfg);

/// @brief Gets the newest touch coordinates
/// @param obj given touch panel controller object
/// @param touch_detected true if touch is detected
/// @param x x coordinate pointer [12 bit]
/// @param y y coordinate pointer [12 bit]
/// @param flush_fifo flush fifo request
/// @return true if data are valid, false if error or fifo empty
bool stmpe811_get_data(struct stmpe811_obj *obj, bool *touch_detected, uint16_t *x, uint16_t *y, bool flush_fifo);

/// @brief Clear all generated interrupts flags
/// @param obj given touch panel controller object
/// @return true if cleared correctly, otherwise false
bool stmpe811_clear_irq(struct stmpe811_obj *obj);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* STMPE811_H_ */

//------------------------------------------------------------------------------
