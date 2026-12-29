//------------------------------------------------------------------------------

/// @file stmpe811.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "stmpe811.h"

//------------------------------------------------------------------------------

#define STMPE811_CHIP_ID 0x1108

//------------------------------------------------------------------------------

enum stmpe811_reg
{
    STMPE811_REG_CHIP_ID = 0x00,
    STMPE811_REG_ID_VER = 0x02,
    STMPE811_REG_SYS_CTRL1 = 0x03,
    STMPE811_REG_SYS_CTRL2 = 0x04,
    STMPE811_REG_SPI_CFG = 0x08,
    STMPE811_REG_INT_CTRL = 0x09,
    STMPE811_REG_INT_EN = 0x0A,
    STMPE811_REG_INT_STA = 0x0B,
    STMPE811_REG_GPIO_INT_EN = 0x0C,
    STMPE811_REG_GPIO_INT_STA = 0x0D,
    STMPE811_REG_ADC_INT_EN = 0x0E,
    STMPE811_REG_ADC_INT_STA = 0x0F,
    STMPE811_REG_GPIO_SET_PIN = 0x10,
    STMPE811_REG_GPIO_CLR_PIN = 0x11,
    STMPE811_REG_GPIO_MP_STA = 0x12,
    STMPE811_REG_GPIO_DIR = 0x13,
    STMPE811_REG_GPIO_ED = 0x14,
    STMPE811_REG_GPIO_RE = 0x15,
    STMPE811_REG_GPIO_FE = 0x16,
    STMPE811_REG_GPIO_AF = 0x17,
    STMPE811_REG_ADC_CTRL1 = 0x20,
    STMPE811_REG_ADC_CTRL2 = 0x21,
    STMPE811_REG_ADC_CAPT = 0x22,
    STMPE811_REG_ADC_DATA_CH0 = 0x30,
    STMPE811_REG_ADC_DATA_CH1 = 0x32,
    STMPE811_REG_ADC_DATA_CH2 = 0x34,
    STMPE811_REG_ADC_DATA_CH3 = 0x36,
    STMPE811_REG_ADC_DATA_CH4 = 0x38,
    STMPE811_REG_ADC_DATA_CH5 = 0x3A,
    STMPE811_REG_ADC_DATA_CH6 = 0x3C,
    STMPE811_REG_ADC_DATA_CH7 = 0x3E,
    STMPE811_REG_TSC_CTRL = 0x40,
    STMPE811_REG_TSC_CFG = 0x41,
    STMPE811_REG_WDW_TR_X = 0x42,
    STMPE811_REG_WDW_TR_Y = 0x44,
    STMPE811_REG_WDW_BL_X = 0x46,
    STMPE811_REG_WDW_BL_Y = 0x48,
    STMPE811_REG_FIFO_TH = 0x4A,
    STMPE811_REG_FIFO_STA = 0x4B,
    STMPE811_REG_FIFO_SIZE = 0x4C,
    STMPE811_REG_TSC_DATA_X = 0x4D,
    STMPE811_REG_TSC_DATA_Y = 0x4F,
    STMPE811_REG_TSC_DATA_Z = 0x51,
    STMPE811_REG_TSC_FRACTION_Z = 0x56,
    STMPE811_REG_TSC_DATA_XYZ_INC = 0x57,
    STMPE811_REG_TSC_DATA_XYZ_NO_INC = 0xD7,
    STMPE811_REG_TSC_I_DRIVE = 0x58,
    STMPE811_REG_TSC_SHIELD = 0x59,
    STMPE811_REG_TEMP_CTRL = 0x60,
    STMPE811_REG_TEMP_DATA = 0x61,
    STMPE811_REG_TEMP_TH = 0x62,
};

//------------------------------------------------------------------------------

bool stmpe811_init(struct stmpe811_obj *obj, struct stmpe811_cfg *cfg)
{
    if (!obj || !cfg || !cfg->io_read || !cfg->io_write)
        return false;

    obj->io_read = cfg->io_read;
    obj->io_write = cfg->io_write;

    if (cfg->io_init && !cfg->io_init())
        return false;

    uint8_t value = 1 << 1; // soft reset
    obj->io_write(STMPE811_REG_SYS_CTRL1, &value, sizeof(value));

    uint16_t chip_id = 0;
    if (!obj->io_read(STMPE811_REG_CHIP_ID, (uint8_t*)&chip_id, sizeof(chip_id)))
        return false;

    if (chip_id != STMPE811_CHIP_ID)
        return false;
    
    value = 0x0F & ~(0b111); // turn on ADC, TSC, GPIO
    obj->io_write(STMPE811_REG_SYS_CTRL2, &value, sizeof(value));
    
    value = cfg->fifo_threshold;
    obj->io_write(STMPE811_REG_FIFO_TH, &value, sizeof(value));

    value = (cfg->average_ctrl << 6) | (cfg->touch_detect_delay << 3) | cfg->settling_time;
    obj->io_write(STMPE811_REG_TSC_CFG, &value, sizeof(value));

    value = 0; // GPIO AF off
    obj->io_write(STMPE811_REG_GPIO_AF, &value, sizeof(value));
    
    value = (!!cfg->irq_rising_edge_hi_level << 2) | (!!cfg->irq_edge_mode << 1) | !!cfg->irq_en;
    obj->io_write(STMPE811_REG_INT_CTRL, &value, sizeof(value));

    value = 1 << 1; // Fifo threshold IRQ
    obj->io_write(STMPE811_REG_INT_EN, &value, sizeof(value));

    value = (cfg->tracking_idx << 4) | (0b001 << 1) | 1; // OP_MOD to X, Y only, enable TSC
    obj->io_write(STMPE811_REG_TSC_CTRL, &value, sizeof(value));

    return true;
}

bool stmpe811_get_data(struct stmpe811_obj *obj, bool *touch_detected, uint16_t *x, uint16_t *y, bool flush_fifo)
{
    if (!obj || !x || !y || !touch_detected)
        return false;

    uint8_t touch_status = 0;    
    if (!obj->io_read(STMPE811_REG_TSC_CTRL, &touch_status, sizeof(touch_status)))
        return false;

    *touch_detected = touch_status & (1 << 7);

    if (!*touch_detected)
        return false;

    uint8_t fifo_status = 0;    
    if (!obj->io_read(STMPE811_REG_FIFO_STA, &fifo_status, sizeof(fifo_status)))
        return false;

    if (fifo_status & (1 << 5)) // Fifo empty
        return false;
        
    uint8_t data[3] = {0};
    if (!obj->io_read(STMPE811_REG_TSC_DATA_XYZ_NO_INC, data, sizeof(data)))
        return false;

    *x = ((data[0] << 4) | (data[1] >> 4)) & 0xFFF;
    *y = ((data[1] << 8) | data[2]) & 0xFFF;    
    
    if (flush_fifo)
    {
        fifo_status = 1;    
        if (!obj->io_write(STMPE811_REG_FIFO_STA, &fifo_status, sizeof(fifo_status)))
            return false;
        
        fifo_status = 0;    
        if (!obj->io_write(STMPE811_REG_FIFO_STA, &fifo_status, sizeof(fifo_status)))
            return false;
    }
        
    return true;
} 

bool stmpe811_clear_irq(struct stmpe811_obj *obj)
{
    if (!obj)
        return false;

    uint8_t value = 0xFF; // Clear all irq
    if (!obj->io_write(STMPE811_REG_INT_STA, &value, sizeof(value)))
        return false;

    return true;
}

//------------------------------------------------------------------------------
