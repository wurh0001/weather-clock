#include "ui_internal.h"

typedef struct {
    int16_t x;
    const char *name;
    const char *value;
    const char *hint;
    lv_color_t color;
} ui_metric_config_t;

static void create_metric_card(lv_obj_t *screen, const ui_metric_config_t *config)
{
    lv_obj_t *card = ui_panel_create(screen, 116, 58, config->x, 282, &g_ui_theme.panel_alt);
    ui_dot_create(card, 5, config->color, 0, 0);

    lv_obj_t *name = ui_label_create(card, config->name, &g_ui_theme.status);
    lv_obj_set_pos(name, 0, 5);

    lv_obj_t *value = ui_label_create(card, config->value, &g_ui_theme.title);
    lv_obj_set_pos(value, 0, 24);

    lv_obj_t *hint = ui_label_create(card, config->hint, &g_ui_theme.muted);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
}

void ui_metrics_create(lv_obj_t *screen)
{
    const ui_metric_config_t metrics[] = {
        {20, "WIND", "3 m/s", "NE", LV_COLOR_MAKE(0x68, 0xd8, 0xff)},
        {147, "AQI", "42", "Good", LV_COLOR_MAKE(0x7c, 0xe3, 0x8b)},
        {274, "UV", "3", "Low", LV_COLOR_MAKE(0xf6, 0xb5, 0x4a)},
    };

    for (uint32_t i = 0; i < sizeof(metrics) / sizeof(metrics[0]); i++) {
        create_metric_card(screen, &metrics[i]);
    }
}

