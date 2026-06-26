#include "ui_internal.h"

void ui_forecast_create(lv_obj_t *screen)
{
    lv_obj_t *card = ui_panel_create(screen, 370, 62, 20, 432, &g_ui_theme.panel);

    lv_obj_t *today = ui_label_create(card, "Today", &g_ui_theme.muted);
    lv_obj_set_pos(today, 0, 2);

    lv_obj_t *today_v = ui_label_create(card, "28 / 22 C", &g_ui_theme.body);
    lv_obj_set_pos(today_v, 78, 1);

    lv_obj_t *today_w = ui_label_create(card, "Cloudy", &g_ui_theme.small);
    lv_obj_set_pos(today_w, 302, 1);

    lv_obj_t *tomorrow = ui_label_create(card, "Tomorrow", &g_ui_theme.muted);
    lv_obj_set_pos(tomorrow, 0, 32);

    lv_obj_t *tomorrow_v = ui_label_create(card, "30 / 24 C", &g_ui_theme.body);
    lv_obj_set_pos(tomorrow_v, 78, 31);

    lv_obj_t *tomorrow_w = ui_label_create(card, "Clear", &g_ui_theme.small);
    lv_obj_set_pos(tomorrow_w, 315, 31);
}

