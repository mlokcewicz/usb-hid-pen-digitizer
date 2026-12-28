//------------------------------------------------------------------------------

/// @file usb_device.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "usb_device.h"

#include <usb_device.h>
#include <usbd_core.h>
#include <usbd_desc.h>
#include <usbd_msc.h>
#include <usbd_msc_storage.h>

//------------------------------------------------------------------------------

USBD_HandleTypeDef hUsbDeviceHS;

//------------------------------------------------------------------------------

bool usb_device_init(void)
{
    /* Init Device Library, add supported class and start the library. */
    if (USBD_Init(&hUsbDeviceHS, &HS_Desc, DEVICE_HS) != USBD_OK)
        return false;

    if (USBD_RegisterClass(&hUsbDeviceHS, &USBD_MSC) != USBD_OK)
        return false;

    if (USBD_MSC_RegisterStorage(&hUsbDeviceHS, &USBD_MSC_Template_fops) != USBD_OK)
        return false;
        
    if (USBD_Start(&hUsbDeviceHS) != USBD_OK)
        return false;

    return true;
}

//------------------------------------------------------------------------------
