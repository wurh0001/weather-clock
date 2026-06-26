#include "ui_internal.h"

static void create_cloud_icon(lv_obj_t *parent, int16_t x, int16_t y)
{
    lv_obj_t *box = lv_obj_create(parent);
    lv_obj_remove_style_all(box);
    lv_obj_set_size(box, 66, 44);
    lv_obj_set_pos(box, x, y);
    lv_obj_clear_flag(box, LV_OBJ_FLAG_SCROLLABLE);

    lv_color_t cloud = lv_color_hex(0xf2f7ff);
    ui_dot_create(box, 22, cloud, 15, 14);
    ui_dot_create(box, 30, cloud, 30, 5);
    ui_dot_create(box, 20, cloud, 46, 17);

    lv_obj_t *base = lv_obj_create(box);
    lv_obj_remove_style_all(base);
    lv_obj_set_size(base, 46, 18);
    lv_obj_set_pos(base, 15, 25);
    lv_obj_set_style_radius(base, 10, 0);
    lv_obj_set_style_bg_color(base, cloud, 0);
    lv_obj_set_style_bg_opa(base, LV_OPA_COVER, 0);

    ui_dot_create(box, 3, lv_color_hex(0x68d8ff), 22, 41);
    ui_dot_create(box, 3, lv_color_hex(0x68d8ff), 38, 41);
    ui_dot_create(box, 3, lv_color_hex(0x68d8ff), 53, 41);
}

void ui_weather_card_create(lv_obj_t *screen)
{
    lv_obj_t *card = ui_panel_create(screen, 370, 142, 20, 126, &g_ui_theme.panel);

    ui_dot_create(card, 5, lv_color_hex(0x68d8ff), 0, 0);

    lv_obj_t *title = ui_label_create(card, "Cloudy", &g_ui_theme.title);
    lv_obj_set_pos(title, 0, 10);

    lv_obj_t *desc = ui_label_create(card, "Feels like 31 C", &g_ui_theme.muted);
    lv_obj_set_pos(desc, 0, 35);

    lv_obj_t *temp = ui_label_create(card, "28 C", &g_ui_theme.temp);
    lv_obj_set_pos(temp, 0, 67);

    lv_obj_t *right = lv_obj_create(card);
    lv_obj_remove_style_all(right);
    lv_obj_set_size(right, 104, 116);
    lv_obj_set_pos(right, 246, 4);
    lv_obj_clear_flag(right, LV_OBJ_FLAG_SCROLLABLE);

    create_cloud_icon(right, 20, 0);

    lv_obj_t *arc = lv_arc_create(right);
    lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(arc, LV_OBJ_FLAG_CLICKABLE);
    lv_arc_set_range(arc, 0, 100);
    lv_arc_set_value(arc, 62);
    lv_obj_set_size(arc, 62, 62);
    lv_obj_set_pos(arc, 21, 53);
    lv_obj_set_style_arc_color(arc, lv_color_hex(0x26313c), LV_PART_MAIN);
    lv_obj_set_style_arc_width(arc, 5, LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc, lv_color_hex(0xf6b54a), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(arc, 5, LV_PART_INDICATOR);

    lv_obj_t *hum = ui_label_create(right, "62%", &g_ui_theme.body);
    lv_obj_align_to(hum, arc, LV_ALIGN_CENTER, 0, -5);

    lv_obj_t *hum_label = ui_label_create(right, "HUM", &g_ui_theme.status);
    lv_obj_align_to(hum_label, arc, LV_ALIGN_CENTER, 0, 11);
}

