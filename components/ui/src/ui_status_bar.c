#include "ui_internal.h"

void ui_status_bar_create(lv_obj_t *screen)
{
    ui_dot_create(screen, 6, lv_color_hex(0x68d8ff), 20, 17);

    lv_obj_t *city = ui_label_create(screen, "Shanghai", &g_ui_theme.title);
    lv_obj_set_pos(city, 32, 10);

    lv_obj_t *status = ui_label_create(screen, "Wi-Fi  NTP", &g_ui_theme.status);
    lv_obj_align(status, LV_ALIGN_TOP_RIGHT, -20, 13);

    lv_obj_t *time = ui_label_create(screen, "01:58", &g_ui_theme.time);
    lv_obj_set_pos(time, 20, 42);

    lv_obj_t *date = ui_label_create(screen, "Friday, Jun 26", &g_ui_theme.date);
    lv_obj_set_pos(date, 24, 98);

    lv_obj_t *sync = ui_label_create(screen, "Updated 01:55", &g_ui_theme.status);
    lv_obj_align(sync, LV_ALIGN_TOP_RIGHT, -22, 99);
}

