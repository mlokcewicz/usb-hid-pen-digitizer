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

//------------------------------------------------------------------------------
