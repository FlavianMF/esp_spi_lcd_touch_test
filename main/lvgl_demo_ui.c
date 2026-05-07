/*
 * SPDX-FileCopyrightText: 2021-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "lvgl.h"
#include <stdio.h>

static lv_obj_t * label_screen_coord;
static lv_obj_t * label_touch_coord;
static lv_obj_t * label_rotation;
static lv_obj_t * touch_cursor;
static lv_display_rotation_t rotation = LV_DISPLAY_ROTATION_0;

static void btn_cb(lv_event_t * e)
{
    lv_display_t *disp = lv_event_get_user_data(e);
    rotation++;
    if (rotation > LV_DISPLAY_ROTATION_270) {
        rotation = LV_DISPLAY_ROTATION_0;
    }
    lv_display_set_rotation(disp, rotation);

    const char * rot_str = "0";
    if(rotation == LV_DISPLAY_ROTATION_90) rot_str = "90";
    else if(rotation == LV_DISPLAY_ROTATION_180) rot_str = "180";
    else if(rotation == LV_DISPLAY_ROTATION_270) rot_str = "270";

    lv_label_set_text_fmt(label_rotation, "Rotation: %s", rot_str);
}

extern uint16_t last_touch_x;
extern uint16_t last_touch_y;

static void ui_timer_cb(lv_timer_t * t)
{
    lv_indev_t * indev = lv_indev_get_next(NULL);
    if(indev && lv_indev_get_type(indev) == LV_INDEV_TYPE_POINTER) {
        lv_point_t p;
        lv_indev_get_point(indev, &p);
        lv_indev_state_t state = lv_indev_get_state(indev);

        if(state == LV_INDEV_STATE_PRESSED) {
            lv_label_set_text_fmt(label_screen_coord, "Screen X: %d, Y: %d", (int)p.x, (int)p.y);
            lv_label_set_text_fmt(label_touch_coord, "Touch X: %d, Y: %d", (int)last_touch_x, (int)last_touch_y);
            
            lv_obj_set_pos(touch_cursor, p.x - 10, p.y - 10);
            lv_obj_remove_flag(touch_cursor, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(touch_cursor, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

void example_lvgl_demo_ui(lv_display_t *disp)
{
    lv_obj_t *scr = lv_display_get_screen_active(disp);
    lv_obj_set_style_bg_color(scr, lv_palette_main(LV_PALETTE_GREY), 0);

    /* Create labels to display coordinates */
    label_screen_coord = lv_label_create(scr);
    lv_label_set_text(label_screen_coord, "Screen X: 0, Y: 0");
    lv_obj_align(label_screen_coord, LV_ALIGN_TOP_MID, 0, 20);

    label_touch_coord = lv_label_create(scr);
    lv_label_set_text(label_touch_coord, "Touch X: 0, Y: 0");
    lv_obj_align(label_touch_coord, LV_ALIGN_TOP_MID, 0, 50);

    label_rotation = lv_label_create(scr);
    lv_label_set_text(label_rotation, "Rotation: 0");
    lv_obj_align(label_rotation, LV_ALIGN_TOP_MID, 0, 80);

    /* Create a button to rotate the screen */
    lv_obj_t * btn = lv_button_create(scr);
    lv_obj_t * lbl = lv_label_create(btn);
    lv_label_set_text_static(lbl, LV_SYMBOL_REFRESH" ROTATE");
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_add_event_cb(btn, btn_cb, LV_EVENT_CLICKED, disp);

    /* Create a cursor to show touch position */
    touch_cursor = lv_obj_create(scr);
    lv_obj_set_size(touch_cursor, 20, 20);
    lv_obj_set_style_radius(touch_cursor, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(touch_cursor, lv_palette_main(LV_PALETTE_RED), 0);
    lv_obj_set_style_border_width(touch_cursor, 2, 0);
    lv_obj_set_style_border_color(touch_cursor, lv_color_white(), 0);
    lv_obj_add_flag(touch_cursor, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(touch_cursor, LV_OBJ_FLAG_CLICKABLE);

    /* Create a timer to update the labels */
    lv_timer_create(ui_timer_cb, 50, NULL);
}
