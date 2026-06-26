#pragma once

#include <stdint.h>

#include "lvgl.h"

#define UI_SCREEN_WIDTH 410
#define UI_SCREEN_HEIGHT 502

typedef struct {
    lv_style_t screen;
    lv_style_t status;
    lv_style_t time;
    lv_style_t date;
    lv_style_t panel;
    lv_style_t panel_alt;
    lv_style_t title;
    lv_style_t body;
    lv_style_t muted;
    lv_style_t temp;
    lv_style_t small;
    lv_style_t tiny;
    lv_style_t accent;
} ui_theme_t;

extern ui_theme_t g_ui_theme;

void ui_theme_init(void);

lv_obj_t *ui_label_create(lv_obj_t *parent, const char *text, lv_style_t *style);
lv_obj_t *ui_panel_create(lv_obj_t *parent, int16_t w, int16_t h, int16_t x, int16_t y, lv_style_t *style);
lv_obj_t *ui_dot_create(lv_obj_t *parent, int16_t size, lv_color_t color, int16_t x, int16_t y);

void ui_status_bar_create(lv_obj_t *screen);
void ui_weather_card_create(lv_obj_t *screen);
void ui_metrics_create(lv_obj_t *screen);
void ui_hourly_create(lv_obj_t *screen);
void ui_forecast_create(lv_obj_t *screen);

