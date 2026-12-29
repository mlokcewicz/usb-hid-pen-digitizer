//------------------------------------------------------------------------------

/// @file ili9341.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef ILI9341_H_
#define ILI9341_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

/* Display parameters for SF-TC240T-9370A-T */
#define ILI9341_HSYNC_WIDTH 10
#define ILI9341_VSYNC_HEIGHT 2
#define ILI9341_HBP 20
#define ILI9341_VBP 2
#define ILI9341_HFP 10
#define ILI9341_VFP 4
#define ILI9341_ACTIVE_WIDTH 240
#define ILI9341_ACTIVE_HEIGHT 320
#define ILI9341_ACTIVE_WIDTH_LANDSCAPE 320
#define ILI9341_ACTIVE_HEIGHT_LANDSCAPE 240
#define ILI9341_SIGNAL_WIDTH 320
#define ILI9341_SIGNAL_HEIGHT 320

#define ILI9341_HSYNC_ACTIVE_HI 0
#define ILI9341_VSYNC_ACTIVE_HI 0
#define ILI9341_DE_ACTIVE_HI 0
#define ILI9341_PIXEL_CLOCK_INVERTED 0

/* Level 1 Commands */
#define ILI9341_CMD_SWRESET             0x01   /* Software Reset */
#define ILI9341_CMD_READ_DISPLAY_ID     0x04   /* Read display identification information */
#define ILI9341_CMD_RDDST               0x09   /* Read Display Status */
#define ILI9341_CMD_RDDPM               0x0A   /* Read Display Power Mode */
#define ILI9341_CMD_RDDMADCTL           0x0B   /* Read Display MADCTL */
#define ILI9341_CMD_RDDCOLMOD           0x0C   /* Read Display Pixel Format */
#define ILI9341_CMD_RDDIM               0x0D   /* Read Display Image Format */
#define ILI9341_CMD_RDDSM               0x0E   /* Read Display Signal Mode */
#define ILI9341_CMD_RDDSDR              0x0F   /* Read Display Self-Diagnostic Result */
#define ILI9341_CMD_SPLIN               0x10   /* Enter Sleep Mode */
#define ILI9341_CMD_SLEEP_OUT           0x11   /* Sleep out register */
#define ILI9341_CMD_PTLON               0x12   /* Partial Mode ON */
#define ILI9341_CMD_NORMAL_MODE_ON      0x13   /* Normal Display Mode ON */
#define ILI9341_CMD_DINVOFF             0x20   /* Display Inversion OFF */
#define ILI9341_CMD_DINVON              0x21   /* Display Inversion ON */
#define ILI9341_CMD_GAMMA               0x26   /* Gamma register */
#define ILI9341_CMD_DISPLAY_OFF         0x28   /* Display off register */
#define ILI9341_CMD_DISPLAY_ON          0x29   /* Display on register */
#define ILI9341_CMD_COLUMN_ADDR         0x2A   /* Colomn address register */ 
#define ILI9341_CMD_PAGE_ADDR           0x2B   /* Page address register */ 
#define ILI9341_CMD_GRAM                0x2C   /* GRAM register */   
#define ILI9341_CMD_RGBSET              0x2D   /* Color SET */   
#define ILI9341_CMD_RAMRD               0x2E   /* Memory Read */   
#define ILI9341_CMD_PLTAR               0x30   /* Partial Area */   
#define ILI9341_CMD_VSCRDEF             0x33   /* Vertical Scrolling Definition */   
#define ILI9341_CMD_TEOFF               0x34   /* Tearing Effect Line OFF */   
#define ILI9341_CMD_TEON                0x35   /* Tearing Effect Line ON */   
#define ILI9341_CMD_MAC                 0x36   /* Memory Access Control register*/
#define ILI9341_CMD_VSCRSADD            0x37   /* Vertical Scrolling Start Address */   
#define ILI9341_CMD_IDMOFF              0x38   /* Idle Mode OFF */   
#define ILI9341_CMD_IDMON               0x39   /* Idle Mode ON */   
#define ILI9341_CMD_PIXEL_FORMAT        0x3A   /* Pixel Format register */
#define ILI9341_CMD_WRITE_MEM_CONTINUE  0x3C   /* Write Memory Continue */   
#define ILI9341_CMD_READ_MEM_CONTINUE   0x3E   /* Read Memory Continue */   
#define ILI9341_CMD_SET_TEAR_SCANLINE   0x44   /* Set Tear Scanline */   
#define ILI9341_CMD_GET_SCANLINE        0x45   /* Get Scanline */   
#define ILI9341_CMD_WDB                 0x51   /* Write Brightness Display register */
#define ILI9341_CMD_RDDISBV             0x52   /* Read Display Brightness */   
#define ILI9341_CMD_WCD                 0x53   /* Write Control Display register*/
#define ILI9341_CMD_RDCTRLD             0x54   /* Read CTRL Display */   
#define ILI9341_CMD_WRCABC              0x55   /* Write Content Adaptive Brightness Control */   
#define ILI9341_CMD_RDCABC              0x56   /* Read Content Adaptive Brightness Control */   
#define ILI9341_CMD_WRITE_CABC          0x5E   /* Write CABC Minimum Brightness */   
#define ILI9341_CMD_READ_CABC           0x5F   /* Read CABC Minimum Brightness */   
#define ILI9341_CMD_READ_ID1            0xDA   /* Read ID1 */
#define ILI9341_CMD_READ_ID2            0xDB   /* Read ID2 */
#define ILI9341_CMD_READ_ID3            0xDC   /* Read ID3 */

/* Level 2 Commands */
#define ILI9341_CMD_RGB_INTERFACE       0xB0   /* RGB Interface Signal Control */
#define ILI9341_CMD_FRMCTR1             0xB1   /* Frame Rate Control (In Normal Mode) */
#define ILI9341_CMD_FRMCTR2             0xB2   /* Frame Rate Control (In Idle Mode) */
#define ILI9341_CMD_FRMCTR3             0xB3   /* Frame Rate Control (In Partial Mode) */
#define ILI9341_CMD_INVTR               0xB4   /* Display Inversion Control */
#define ILI9341_CMD_BPC                 0xB5   /* Blanking Porch Control register */
#define ILI9341_CMD_DFC                 0xB6   /* Display Function Control register */
#define ILI9341_CMD_ETMOD               0xB7   /* Entry Mode Set */
#define ILI9341_CMD_BACKLIGHT1          0xB8   /* Backlight Control 1 */
#define ILI9341_CMD_BACKLIGHT2          0xB9   /* Backlight Control 2 */
#define ILI9341_CMD_BACKLIGHT3          0xBA   /* Backlight Control 3 */
#define ILI9341_CMD_BACKLIGHT4          0xBB   /* Backlight Control 4 */
#define ILI9341_CMD_BACKLIGHT5          0xBC   /* Backlight Control 5 */
#define ILI9341_CMD_BACKLIGHT7          0xBE   /* Backlight Control 7 */
#define ILI9341_CMD_BACKLIGHT8          0xBF   /* Backlight Control 8 */
#define ILI9341_CMD_POWER1              0xC0   /* Power Control 1 register */
#define ILI9341_CMD_POWER2              0xC1   /* Power Control 2 register */
#define ILI9341_CMD_VCOM1               0xC5   /* VCOM Control 1 register */
#define ILI9341_CMD_VCOM2               0xC7   /* VCOM Control 2 register */
#define ILI9341_CMD_NVMWR               0xD0   /* NV Memory Write */
#define ILI9341_CMD_NVMPKEY             0xD1   /* NV Memory Protection Key */
#define ILI9341_CMD_RDNVM               0xD2   /* NV Memory Status Read */
#define ILI9341_CMD_READ_ID4            0xD3   /* Read ID4 */
#define ILI9341_CMD_PGAMMA              0xE0   /* Positive Gamma Correction register */
#define ILI9341_CMD_NGAMMA              0xE1   /* Negative Gamma Correction register */
#define ILI9341_CMD_DGAMCTRL1           0xE2   /* Digital Gamma Control 1 */
#define ILI9341_CMD_DGAMCTRL2           0xE3   /* Digital Gamma Control 2 */
#define ILI9341_CMD_INTERFACE           0xF6   /* Interface control register */

/* Extend register commands */
#define ILI9341_CMD_POWERA              0xCB   /* Power control A register */
#define ILI9341_CMD_POWERB              0xCF   /* Power control B register */
#define ILI9341_CMD_DTCA                0xE8   /* Driver timing control A */
#define ILI9341_CMD_DTCB                0xEA   /* Driver timing control B */
#define ILI9341_CMD_POWER_SEQ           0xED   /* Power on sequence register */
#define ILI9341_CMD_3GAMMA_EN           0xF2   /* 3 Gamma enable register */
#define ILI9341_CMD_PRC                 0xF7   /* Pump ratio control register */

/* Size of read registers */
#define ILI9341_READ_ID4_SIZE           3      /* Size of Read ID4 */

//------------------------------------------------------------------------------

typedef bool (*ili9341_io_init_cb)(void);
typedef void (*ili9341_io_delay_cb)(uint32_t ms);
typedef void (*ili9341_io_dcx_set_cb)(bool state);
typedef bool (*ili9341_io_transmit_cb)(uint8_t *data, uint32_t len);

//------------------------------------------------------------------------------

struct ili9341_cfg
{
    ili9341_io_init_cb io_init;
    ili9341_io_delay_cb io_delay;
    ili9341_io_dcx_set_cb dcx_set;
    ili9341_io_transmit_cb io_transmit;
    
    bool landscape_orientation;
};

struct ili9341_obj
{
    ili9341_io_dcx_set_cb dcx_set;
    ili9341_io_transmit_cb io_transmit;
};

//------------------------------------------------------------------------------

/// @brief Initializes ILI9341 LCD controller
/// @param obj given LCD controller object
/// @param cfg given LCD controller configuration
/// @return true if initialized correctly, otherwise false
bool ili9341_init(struct ili9341_obj *obj, struct ili9341_cfg *cfg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* ILI9341_H_ */

//------------------------------------------------------------------------------
