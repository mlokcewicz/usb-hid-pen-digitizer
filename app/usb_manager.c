//------------------------------------------------------------------------------

/// @file usb_manager.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "usb_manager.h"

#include <usbd_core.h>
#include <usbd_desc.h>
#include <usbd_customhid.h>
#include <usbd_customhid_if.h>

//------------------------------------------------------------------------------

#define USB_MANAGER_PEN_FLAG_TIP_SWITCH     (1U << 0)
#define USB_MANAGER_PEN_FLAG_IN_RANGE       (1U << 1)
#define USB_MANAGER_PEN_FLAG_BARREL_SWITCH  (1U << 2)

//------------------------------------------------------------------------------

struct usb_manager_pen_report
{
    uint8_t  report_id;
    uint8_t  flags;
    uint16_t x;
    uint16_t y;
} __packed;

//------------------------------------------------------------------------------

USBD_HandleTypeDef hUsbDeviceHS;

//------------------------------------------------------------------------------

bool usb_manager_init(void)
{
    /* Init Device Library, add supported class and start the library. */
    if (USBD_Init(&hUsbDeviceHS, &HS_Desc, DEVICE_HS) != USBD_OK)
        return false;

    if (USBD_RegisterClass(&hUsbDeviceHS, &USBD_CUSTOM_HID) != USBD_OK)
        return false;

    if (USBD_CUSTOM_HID_RegisterInterface(&hUsbDeviceHS, &USBD_CustomHID_fops) != USBD_OK)
        return false;
        
    if (USBD_Start(&hUsbDeviceHS) != USBD_OK)
        return false;

    return true;
}

bool usb_manager_send_pos(bool touch_detected, uint16_t x, uint16_t y)
{
    struct usb_manager_pen_report report = {0};

    report.report_id = 1;
    report.flags = touch_detected ? (USB_MANAGER_PEN_FLAG_TIP_SWITCH | USB_MANAGER_PEN_FLAG_IN_RANGE) : 0x00;

    x <<= 3;
    y <<= 3;

    x = ((UINT16_MAX - 1) >> 1) - x;

    report.x = x;
    report.y = y;

    return USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, (uint8_t*)&report, sizeof(report)) == USBD_OK;
}

//------------------------------------------------------------------------------
