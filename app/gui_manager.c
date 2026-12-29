//------------------------------------------------------------------------------

/// @file gui_manager.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "gui_manager.h"

#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

#include <lvgl/lvgl.h>

#include <usb_manager.h>

//------------------------------------------------------------------------------

#include <ili9341.h>
#include <stmpe811.h>
#include <ltdc.h>
__attribute__((section(".ext_ram"))) uint8_t disp_buf1[ILI9341_ACTIVE_WIDTH * ILI9341_ACTIVE_HEIGHT * 3];
__attribute__((section(".ext_ram"))) uint8_t disp_buf2[ILI9341_ACTIVE_WIDTH * ILI9341_ACTIVE_HEIGHT * 3];

extern struct stmpe811_obj stmpe811_1_obj;


//------------------------------------------------------------------------------

lv_obj_t * label;

static void my_flush_cb(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
    lv_display_flush_ready(display);
    
    // if (!lv_display_flush_is_last(display)) 
    // {
    //     lv_display_flush_ready(display);
    //     return;
    // }
    
    // ltdc_set_frame_buf((uint32_t)px_map, display);
}

#include <stm32f4xx_hal.h>
#include <usbd_core.h>
#include <usbd_customhid.h>

typedef struct __attribute__((packed))
{
    uint8_t  report_id;
    uint8_t  flags;
    uint16_t x;
    uint16_t y;
} pen_report_t;

#define PEN_TIP_SWITCH     (1U << 0)
#define PEN_IN_RANGE       (1U << 1)
#define PEN_BARREL_SWITCH  (1U << 2)

extern USBD_HandleTypeDef hUsbDeviceHS;

lv_obj_t *dot;

static void my_input_read_cb(lv_indev_t * indev, lv_indev_data_t * data)
{
    uint16_t x = 0;
    uint16_t y = 0;
    data->state = LV_INDEV_STATE_RELEASED;

    static uint8_t report[6];

    bool touch_detected = false;

    if (!stmpe811_get_data(&stmpe811_1_obj, &touch_detected, &x, &y, false))
    {
        if (!touch_detected)
        {
            report[1] = 0x00; // Pen up
            USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, report, 6);
        }

        return;
    }
    
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = ILI9341_ACTIVE_WIDTH - 1 - (ILI9341_ACTIVE_WIDTH * x >> 12);
    data->point.y = ILI9341_ACTIVE_HEIGHT * y >> 12;

    data->continue_reading = true;

        lv_obj_set_pos(dot, data->point.x, data->point.y);

    // char buf[100] = {0};
    // sprintf(buf, "X: %ld, Y: %ld      ", data->point.x, data->point.y);
    // lv_label_set_text(label, buf);

    report[0] = 1;
    report[1] = 0x03; // Tip Switch + In Range

    x <<= 3;
    y <<= 3;

    x = ((UINT16_MAX - 1)  >> 1) - x;

    report[2] = x & 0xFF;
    report[3] = x >> 8;
    report[4] = y & 0xFF;
    report[5] = y >> 8;

    USBD_CUSTOM_HID_SendReport(&hUsbDeviceHS, report, 6);



}

//------------------------------------------------------------------------------
SemaphoreHandle_t touch_semph;

void touch_exti_cb(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    
    xSemaphoreGiveFromISR(touch_semph, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void ltdc_reg_reloaded(void *arg)
{
    // lv_display_flush_ready((lv_display_t *)arg);
}

void __unused touch_task(void *indev)
{
    while (1)
    {
        if (xSemaphoreTake(touch_semph, 20) == pdTRUE)
            {
                
                /* Call this anywhere you want to read the input device */
                lv_lock();
                while (!stmpe811_clear_irq(&stmpe811_1_obj)) {}; 
                lv_indev_read(indev);
                lv_unlock();
            }
    }     
}

void lv_draw_dma2d_transfer_complete_interrupt_handler(void);


void DMA2D_IRQHandler(void)
{
    if (DMA2D->ISR & DMA2D_ISR_TCIF)
    {
        DMA2D->IFCR = DMA2D_IFCR_CTCIF;
        lv_draw_dma2d_transfer_complete_interrupt_handler();
    }
}

bool gui_manager_init(void)
{
    return true;
}

bool gui_manager_process(void)
{
    touch_semph = xSemaphoreCreateBinary();

    usb_manager_init();

    NVIC_SetPriority(DMA2D_IRQn, 6);


    lv_init();
    lv_tick_set_cb(xTaskGetTickCount);
    lv_display_t *disp = lv_display_create(ILI9341_ACTIVE_WIDTH, ILI9341_ACTIVE_HEIGHT);
    // lv_display_set_buffers(disp, disp_buf1, disp_buf2, sizeof(disp_buf1), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_buffers(disp, disp_buf1, NULL, sizeof(disp_buf1), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(disp, my_flush_cb);

    /* Polling mode */
    lv_indev_t *indev = lv_indev_create();     
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_input_read_cb); 

    /* Update the input device's running mode to LV_INDEV_MODE_EVENT */
    lv_indev_set_mode(indev, LV_INDEV_MODE_EVENT);

    label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello LVGL!");

dot = lv_obj_create(lv_screen_active());

lv_obj_remove_style_all(dot);
lv_obj_set_size(dot, 10, 10);
lv_obj_set_style_bg_color(dot, lv_color_black(), 0);
lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
// lv_obj_remove_flag(dot, LV_OBJ_FLAG_CLICKABLE);

    // lv_obj_t * screen = lv_screen_active();
    // /* Tap a day to select it; use the header arrows to jump between months. */
    // lv_obj_t * calendar = lv_calendar_create(screen);
    // lv_obj_set_size(calendar, 230, 200);
    // lv_obj_set_align(calendar, LV_ALIGN_CENTER);
    // lv_calendar_set_today_year(calendar, 2026);
    // lv_calendar_set_today_month(calendar, 5);
    // lv_calendar_set_today_day(calendar, 15);
    // lv_calendar_set_shown_year(calendar, 2026);
    // lv_calendar_set_shown_month(calendar, 5);
    // lv_calendar_add_header_arrow(calendar);



    // xTaskCreate(touch_task, "TOUCH", 500, indev, 6, NULL);


    while (1)
    {
        uint32_t time_till_next = lv_timer_handler();

        /*If there is nothing to do now, check again a little bit later.*/
        if (time_till_next == LV_NO_TIMER_READY)
            time_till_next = LV_DEF_REFR_PERIOD; /* 33 ms by default in lv_conf.h */

        // lv_sleep_ms(time_till_next);
        // (void)time_till_next;

        if (xSemaphoreTake(touch_semph, time_till_next) == pdTRUE)
        {
            stmpe811_clear_irq(&stmpe811_1_obj);

            /* Call this anywhere you want to read the input device */
            lv_indev_read(indev);
        }

        // vTaskDelay(10);
    }
}

//------------------------------------------------------------------------------
