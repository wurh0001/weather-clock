#include "ui_internal.h"

void ui_hourly_create(lv_obj_t *screen)
{
    lv_obj_t *strip = ui_panel_create(screen, 370, 70, 20, 350, &g_ui_theme.panel);

    lv_obj_t *title = ui_label_create(strip, "Next hours", &g_ui_theme.status);
    lv_obj_set_pos(title, 0, 0);

    static const char *times[] = {"02", "05", "08", "11", "14"};
    static const int temps[] = {27, 26, 28, 30, 29};
    static const int bars[] = {34, 24, 48, 58, 44};

    for (int i = 0; i < 5; i++) {
        int x = 11 + i * 68;

        lv_obj_t *time = ui_label_create(strip, times[i], &g_ui_theme.muted);
        lv_obj_set_width(time, 48);
        lv_obj_set_style_text_align(time, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_pos(time, x, 19);

        lv_obj_t *bar = lv_bar_create(strip);
        lv_obj_remove_style_all(bar);
        lv_obj_set_size(bar, 5, 25);
        lv_obj_set_pos(bar, x + 21, 34);
        lv_bar_set_range(bar, 0, 60);
        lv_bar_set_value(bar, bars[i], LV_ANIM_OFF);
        lv_obj_set_style_radius(bar, 3, LV_PART_MAIN);
        lv_obj_set_style_bg_color(bar, lv_color_hex(0x252b32), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(bar, 3, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(bar, i == 3 ? lv_color_hex(0xf6b54a) : lv_color_hex(0x68d8ff), LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);

        char temp_text[8];
        lv_snprintf(temp_text, sizeof(temp_text), "%dC", temps[i]);

        lv_obj_t *temp = ui_label_create(strip, temp_text, &g_ui_theme.muted);
        lv_obj_set_width(temp, 48);
        lv_obj_set_style_text_align(temp, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_pos(temp, x, 41);
    }
}

