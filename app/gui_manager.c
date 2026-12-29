//------------------------------------------------------------------------------

/// @file gui_manager.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "gui_manager.h"

#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

#include <hal.h>

#include <lvgl/lvgl.h>

//------------------------------------------------------------------------------

lv_obj_t *label;
lv_obj_t *dot;

struct gui_manager_context
{
    gui_manager_touch_detected_cb touch_det_cb;
    SemaphoreHandle_t touch_semph;
    lv_indev_t *touch_indev;
};

static struct gui_manager_context ctx;

//------------------------------------------------------------------------------
/* HAL callbacks */

void hal_touch_exti_cb(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    
    xSemaphoreGiveFromISR(ctx.touch_semph, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void hal_ltdc_reg_reloaded_cb(void *arg)
{
    lv_display_flush_ready((lv_display_t *)arg);
}

void hal_dma2d_transfer_complete_cb(void)
{
    extern void lv_draw_dma2d_transfer_complete_interrupt_handler(void);

    lv_draw_dma2d_transfer_complete_interrupt_handler();
}

//------------------------------------------------------------------------------
/* LVGL callbacks */

static void my_flush_cb(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
    if (!lv_display_flush_is_last(display)) 
    {
        lv_display_flush_ready(display);
        return;
    }
    
    hal_set_display_frame_buf((uint32_t)px_map, display);
}


static void my_input_read_cb(lv_indev_t * indev, lv_indev_data_t * data)
{
    bool touch_detected = false;
    uint16_t x = 0;
    uint16_t y = 0;

    data->state = LV_INDEV_STATE_RELEASED;

    if (!hal_get_touch_data(&touch_detected, &x, &y))
    {
        if (!touch_detected)
        {
            if (ctx.touch_det_cb)
                ctx.touch_det_cb(touch_detected, x, y);
        }

        return;
    }
    
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = HAL_DISP_WIDTH - 1 - (HAL_DISP_WIDTH * x >> 12);
    data->point.y = HAL_DISP_HEIGHT * y >> 12;

    data->continue_reading = true;

    lv_obj_set_pos(dot, data->point.x, data->point.y);

    // char buf[100] = {0};
    // sprintf(buf, "X: %ld, Y: %ld      ", data->point.x, data->point.y);
    // lv_label_set_text(label, buf);

    if (ctx.touch_det_cb)
        ctx.touch_det_cb(touch_detected, x, y);
}

//------------------------------------------------------------------------------

bool gui_manager_init(gui_manager_touch_detected_cb touch_det_cb)
{
    ctx.touch_semph = xSemaphoreCreateBinary();

    ctx.touch_det_cb = touch_det_cb;

    lv_init();
    lv_tick_set_cb(xTaskGetTickCount);
    lv_display_t *disp = lv_display_create(HAL_DISP_WIDTH, HAL_DISP_HEIGHT);
    lv_display_set_buffers(disp, hal_get_display_buf(0), hal_get_display_buf(1), hal_get_display_buf_size(0), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(disp, my_flush_cb);

    /* Polling mode */
    ctx.touch_indev = lv_indev_create();
    lv_indev_set_type(ctx.touch_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(ctx.touch_indev, my_input_read_cb);

    /* Update the input device's running mode to LV_INDEV_MODE_EVENT */
    lv_indev_set_mode(ctx.touch_indev, LV_INDEV_MODE_EVENT);

    label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello LVGL!");

    dot = lv_obj_create(lv_screen_active());

    lv_obj_remove_style_all(dot);
    lv_obj_set_size(dot, 10, 10);
    lv_obj_set_style_bg_color(dot, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);

    return true;
}

void gui_manager_process(void)
{
    uint32_t time_till_next = lv_timer_handler();

    /*If there is nothing to do now, check again a little bit later.*/
    if (time_till_next == LV_NO_TIMER_READY)
        time_till_next = LV_DEF_REFR_PERIOD; /* 33 ms by default in lv_conf.h */

    if (xSemaphoreTake(ctx.touch_semph, time_till_next) == pdTRUE)
        lv_indev_read(ctx.touch_indev);
}

//------------------------------------------------------------------------------
