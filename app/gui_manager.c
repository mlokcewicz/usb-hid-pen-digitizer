//------------------------------------------------------------------------------

/// @file gui_manager.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "gui_manager.h"

#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

#include <lvgl/lvgl.h>

#include <hal.h>

//------------------------------------------------------------------------------

struct gui_manager_context
{
    gui_manager_touch_detected_cb touch_det_cb;
    SemaphoreHandle_t touch_semph;
   
    lv_indev_t *touch_indev;

    lv_obj_t *buttonmatrix;
    lv_obj_t *container;
    lv_obj_t *canvas;

    lv_layer_t layer;
    lv_draw_line_dsc_t line_dsc;
};

//------------------------------------------------------------------------------

static struct gui_manager_context ctx;

extern void lv_draw_dma2d_transfer_complete_interrupt_handler(void);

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
    lv_draw_dma2d_transfer_complete_interrupt_handler();
}

//------------------------------------------------------------------------------
/* Drawing helpers */

static void line_clear(void)
{
    lv_canvas_fill_bg(ctx.canvas, lv_color_hex(0xFFFFFF), LV_OPA_COVER);
}

static void line_reset(void)
{
    ctx.line_dsc.p2.x = 0;
    ctx.line_dsc.p2.y = 0;
}

static void line_append(uint16_t x, uint16_t y)
{
    if (ctx.line_dsc.p2.x == 0 && ctx.line_dsc.p2.y == 0)
    {
        ctx.line_dsc.p2.x = x;
        ctx.line_dsc.p2.y = y;
        
        return;
    }

    ctx.line_dsc.p1.x = ctx.line_dsc.p2.x;
    ctx.line_dsc.p1.y = ctx.line_dsc.p2.y;
    ctx.line_dsc.p2.x = x;
    ctx.line_dsc.p2.y = y;
    lv_draw_line(&ctx.layer, &ctx.line_dsc);
    
    lv_canvas_finish_layer(ctx.canvas, &ctx.layer);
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

    bool data_valid = hal_get_touch_data(&touch_detected, &x, &y);

    data->state = touch_detected ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;

    if (data_valid)
    {
        data->point.x = (HAL_DISP_WIDTH * x >> 12);
        data->point.y = (HAL_DISP_HEIGHT * y >> 12);
    }
    
    bool is_within_container = lv_obj_is_pressed(ctx.container);
    bool barrel_sw = lv_buttonmatrix_has_button_ctrl(ctx.buttonmatrix, 0, LV_BUTTONMATRIX_CTRL_CHECKED);
    bool eraser_sw = lv_buttonmatrix_has_button_ctrl(ctx.buttonmatrix, 1, LV_BUTTONMATRIX_CTRL_CHECKED);

    if ((data_valid || !touch_detected) && is_within_container)
    {
        if (ctx.touch_det_cb)
            ctx.touch_det_cb((touch_detected || data_valid), x, y, barrel_sw, eraser_sw);
    }
    
    if (data_valid && is_within_container)
        line_append(data->point.x, data->point.y);
    else if (!touch_detected)
        line_reset();
}

//------------------------------------------------------------------------------
/* Widgets */

static void button_event_cb(lv_event_t * e)
{
    lv_obj_t * bm = lv_event_get_target_obj(e);
    uint32_t id = lv_buttonmatrix_get_selected_button(bm);

    if (id == 2)
        line_clear();
}

static void create_buttonmatrix_button_ctrl(void)
{
    ctx.buttonmatrix = lv_buttonmatrix_create(lv_screen_active());
    lv_obj_set_align(ctx.buttonmatrix, LV_ALIGN_RIGHT_MID);
    lv_obj_set_size(ctx.buttonmatrix, lv_pct(20), lv_pct(100));
    // lv_label_set_text(label1, LV_SYMBOL_OK);

    static const char * buttonmatrix_map_0[] = {"BARREL", "\n", "ERASER", "\n", LV_SYMBOL_TRASH, NULL};
    lv_buttonmatrix_set_map(ctx.buttonmatrix, buttonmatrix_map_0);
    
    static const lv_buttonmatrix_ctrl_t buttonmatrix_ctrl_map_0[] = {(lv_buttonmatrix_ctrl_t)(LV_BUTTONMATRIX_CTRL_CHECKABLE), (lv_buttonmatrix_ctrl_t)(LV_BUTTONMATRIX_CTRL_CHECKABLE), (lv_buttonmatrix_ctrl_t)(LV_BUTTONMATRIX_CTRL_CLICK_TRIG)};
    lv_buttonmatrix_set_ctrl_map(ctx.buttonmatrix, buttonmatrix_ctrl_map_0);

    lv_obj_add_event_cb(ctx.buttonmatrix, button_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    static lv_style_t style_bm_item;
    static lv_style_t style_bm_item_checked;
    lv_style_init(&style_bm_item);
    lv_style_init(&style_bm_item_checked);
    lv_style_set_bg_opa(&style_bm_item, (255 * 100 / 100));
    lv_style_set_bg_color(&style_bm_item, lv_color_hex(0xf3f4f6 * 2));
    lv_style_set_radius(&style_bm_item, 8);
    lv_style_set_border_color(&style_bm_item, lv_color_hex(0xd1d5db));
    lv_style_set_border_width(&style_bm_item, 1);
    lv_style_set_text_color(&style_bm_item, lv_color_hex(0x111827));
    lv_style_set_text_font(&style_bm_item, LV_FONT_DEFAULT_MONTSERRAT_10);
    lv_style_set_text_font(&style_bm_item_checked, LV_FONT_DEFAULT_MONTSERRAT_10);
    lv_style_set_bg_color(&style_bm_item_checked, lv_color_hex(0x6366f1));
    lv_style_set_text_color(&style_bm_item_checked, lv_color_hex(0xffffff));
    lv_style_set_outline_color(&style_bm_item_checked, lv_color_hex(0x6366f1));
    lv_style_set_outline_width(&style_bm_item_checked, 3);
    lv_style_set_outline_pad(&style_bm_item_checked, 2);
    lv_style_set_outline_opa(&style_bm_item_checked, 80);

    lv_obj_t * screen = ctx.container;
    lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_flex_main_place(screen, LV_FLEX_ALIGN_CENTER, 0);
    lv_obj_set_style_flex_cross_place(screen, LV_FLEX_ALIGN_CENTER, 0);
    lv_obj_set_style_flex_track_place(screen, LV_FLEX_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_row(screen, 16, 0);
    
    lv_obj_set_style_bg_color(ctx.buttonmatrix, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_border_color(ctx.buttonmatrix, lv_color_hex(0xe5e7eb), 0);
    lv_obj_set_style_border_width(ctx.buttonmatrix, 1, 0);
    lv_obj_set_style_radius(ctx.buttonmatrix, 10, 0);
    lv_obj_set_style_pad_all(ctx.buttonmatrix, 6, 0);
    lv_obj_set_style_pad_row(ctx.buttonmatrix, 6, 0);
    lv_obj_set_style_pad_column(ctx.buttonmatrix, 6, 0);
    lv_obj_add_style(ctx.buttonmatrix, &style_bm_item, LV_PART_ITEMS);
    lv_obj_add_style(ctx.buttonmatrix, &style_bm_item_checked, LV_PART_ITEMS | LV_STATE_CHECKED);
}

static void create_main_container(void)
{
    #define ACCENT (lv_color_hex(0x6366f1))

    static lv_style_t style_framed;
    lv_style_init(&style_framed);
    lv_style_set_radius(&style_framed, 20);
    lv_style_set_bg_opa(&style_framed, (255 * 100 / 100));
    lv_style_set_bg_color(&style_framed, lv_color_hex(0xffffff));
    lv_style_set_border_color(&style_framed, lv_palette_main(LV_PALETTE_BLUE_GREY));
    lv_style_set_border_width(&style_framed, 4);
    lv_style_set_border_opa(&style_framed, (255 * 60 / 100));

    ctx.container = lv_obj_create(lv_screen_active());
    lv_obj_set_size(ctx.container, lv_pct(80), lv_pct(100));
    lv_obj_set_align(ctx.container, LV_ALIGN_LEFT_MID);
    
    lv_obj_add_style(ctx.container, &style_framed, 0);
}

static void create_main_canvas(void)
{
    lv_obj_update_layout(ctx.container);

    int32_t width = lv_obj_get_content_width(ctx.container);
    int32_t height = lv_obj_get_content_height(ctx.container);

    ctx.canvas = lv_canvas_create(ctx.container);
    lv_canvas_set_buffer(ctx.canvas, hal_get_display_buf(2), width, height, LV_COLOR_FORMAT_RGB565);

    /*Create a canvas and initialize its palette*/
    lv_canvas_fill_bg(ctx.canvas, lv_color_white(), LV_OPA_COVER);
    lv_obj_center(ctx.canvas);

    lv_canvas_init_layer(ctx.canvas, &ctx.layer);

    lv_draw_line_dsc_init(&ctx.line_dsc);
    ctx.line_dsc.color = lv_palette_main(LV_PALETTE_RED);
    ctx.line_dsc.width = 4;
    ctx.line_dsc.round_end = 1;
    ctx.line_dsc.round_start = 1;
}

static void create_info_label(void)
{
    lv_label_set_text(lv_label_create(ctx.container), "USB HID PEN DIGITIZER");
}

//------------------------------------------------------------------------------

bool gui_manager_init(gui_manager_touch_detected_cb touch_det_cb)
{
    ctx.touch_det_cb = touch_det_cb;
    ctx.touch_semph = xSemaphoreCreateBinary();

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

    create_buttonmatrix_button_ctrl();
    create_main_container();
    create_main_canvas();
    create_info_label();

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
