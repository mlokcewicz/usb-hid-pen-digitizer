//------------------------------------------------------------------------------

/// @file ili9341.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "ili9341.h"

#include <gpio.h>

#include <stm32f4xx_hal.h>

//------------------------------------------------------------------------------

void write_data(struct ili9341_obj *obj, bool cmd, uint8_t value)
{
    obj->dcx_set(!cmd);
    
    obj->io_transmit(&value, sizeof(value));
    
    obj->dcx_set(cmd);
}

//------------------------------------------------------------------------------

bool ili9341_init(struct ili9341_obj *obj, struct ili9341_cfg *cfg)
{
    if (!obj || !cfg || !cfg->io_delay || !cfg->dcx_set || !cfg->io_transmit)
        return false;

    obj->dcx_set = cfg->dcx_set;
    obj->io_transmit = cfg->io_transmit;

    if (cfg->io_init && !cfg->io_init())
        return false;

    /* Reference: ILI9341 application note, BOE 3.14" initial code:
     * https://www.cdtech-display.com/wp-content/uploads/2025/04/ILI9341_AN_V0.9_20110422.pdf
     * Valid for for SF-TC240T-9370A-T module
     */
    write_data(obj, true, 0xCA);
    write_data(obj, false, 0xC3);
    write_data(obj, false, 0x08);
    write_data(obj, false, 0x50);

    write_data(obj, true, ILI9341_CMD_POWERB);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0xC1);
    write_data(obj, false, 0x30);
    
    write_data(obj, true, ILI9341_CMD_POWER_SEQ);
    write_data(obj, false, 0x64);
    write_data(obj, false, 0x03);
    write_data(obj, false, 0x12);
    write_data(obj, false, 0x81);

    write_data(obj, true, ILI9341_CMD_DTCA);
    write_data(obj, false, 0x85);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x78);

    write_data(obj, true, ILI9341_CMD_POWERA);
    write_data(obj, false, 0x39);
    write_data(obj, false, 0x2C);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x34);
    write_data(obj, false, 0x02);

    write_data(obj, true, ILI9341_CMD_PRC);
    write_data(obj, false, 0x20);

    write_data(obj, true, ILI9341_CMD_DTCB);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x00);

    write_data(obj, true, ILI9341_CMD_FRMCTR1); // Frame rate
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x1B);

    write_data(obj, true, ILI9341_CMD_DFC);
    write_data(obj, false, 0x0A);
    write_data(obj, false, 0xA2);

    write_data(obj, true, ILI9341_CMD_POWER1);
    write_data(obj, false, 0x10);

    write_data(obj, true, ILI9341_CMD_POWER2);
    write_data(obj, false, 0x10);

    write_data(obj, true, ILI9341_CMD_VCOM1);
    write_data(obj, false, 0x45); // BOE reference: 0x30
    write_data(obj, false, 0x15); // BOE reference: 0x50

    write_data(obj, true, ILI9341_CMD_VCOM2);
    write_data(obj, false, 0x90); // BOE reference: 0xA4

    write_data(obj, true, ILI9341_CMD_MAC);
    write_data(obj, false, cfg->landscape_orientation ? 0x6C : 0xC8); // Landscape orientation

    write_data(obj, true, ILI9341_CMD_3GAMMA_EN);
    write_data(obj, false, 0x00);

    write_data(obj, true, ILI9341_CMD_RGB_INTERFACE); // Not sent in BOE example.
    write_data(obj, false, 0xC2);

    write_data(obj, true, ILI9341_CMD_DFC); // Second DFC write is absent from BOE example.
    write_data(obj, false, 0x0A);
    write_data(obj, false, 0xA7);
    write_data(obj, false, 0x27);
    write_data(obj, false, 0x04);

    /* Column and page address commands are absent from the BOE example. */
    write_data(obj, true, ILI9341_CMD_COLUMN_ADDR);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x00);
    write_data(obj, false, cfg->landscape_orientation ? 0x01 : 0x00);
    write_data(obj, false, cfg->landscape_orientation ? 0x3F : 0xEF);
    /* Page address set */
    write_data(obj, true, ILI9341_CMD_PAGE_ADDR);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x00);
    write_data(obj, false, cfg->landscape_orientation ? 0x00: 0x01);
    write_data(obj, false, cfg->landscape_orientation ? 0xEF: 0x3F);
    
    write_data(obj, true, ILI9341_CMD_INTERFACE);
    write_data(obj, false, cfg->landscape_orientation ? 0x00 : 0x01);
    write_data(obj, false, 0x00); // BOE reference: 0x30
    write_data(obj, false, 0x06); // BOE reference: 0x00

    write_data(obj, true, ILI9341_CMD_GAMMA);
    write_data(obj, false, 0x01);

    write_data(obj, true, ILI9341_CMD_PGAMMA);
    write_data(obj, false, 0x0F);
    write_data(obj, false, 0x29);
    write_data(obj, false, 0x24);
    write_data(obj, false, 0x0C);
    write_data(obj, false, 0x0E);
    write_data(obj, false, 0x09);
    write_data(obj, false, 0x4E);
    write_data(obj, false, 0x78);
    write_data(obj, false, 0x3C);
    write_data(obj, false, 0x09);
    write_data(obj, false, 0x13);
    write_data(obj, false, 0x05);
    write_data(obj, false, 0x17);
    write_data(obj, false, 0x11);
    write_data(obj, false, 0x00);

    write_data(obj, true, ILI9341_CMD_NGAMMA);
    write_data(obj, false, 0x00);
    write_data(obj, false, 0x16);
    write_data(obj, false, 0x1B);
    write_data(obj, false, 0x04);
    write_data(obj, false, 0x11);
    write_data(obj, false, 0x07);
    write_data(obj, false, 0x31);
    write_data(obj, false, 0x33);
    write_data(obj, false, 0x42);
    write_data(obj, false, 0x05);
    write_data(obj, false, 0x0C);
    write_data(obj, false, 0x0A);
    write_data(obj, false, 0x28);
    write_data(obj, false, 0x2F);
    write_data(obj, false, 0x0F);

    write_data(obj, true, ILI9341_CMD_SLEEP_OUT);
    
    cfg->io_delay(200); // BOE reference delays 120 ms after SLEEP_OUT.

    write_data(obj, true, ILI9341_CMD_DISPLAY_ON);

    return true;
}

//------------------------------------------------------------------------------
