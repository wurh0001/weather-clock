#include "ui/ui_app.h"

#include "ui_internal.h"

void ui_app_init(void)
{
    ui_theme_init();

    lv_obj_t *screen = lv_scr_act();
    lv_obj_remove_style_all(screen);
    lv_obj_add_style(screen, &g_ui_theme.screen, 0);
    lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    ui_status_bar_create(screen);
    ui_weather_card_create(screen);
    ui_metrics_create(screen);
    ui_hourly_create(screen);
    ui_forecast_create(screen);
}

