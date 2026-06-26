#include "ui_internal.h"

ui_theme_t g_ui_theme;

void ui_theme_init(void)
{
    lv_style_init(&g_ui_theme.screen);
    lv_style_set_bg_color(&g_ui_theme.screen, lv_color_black());
    lv_style_set_bg_opa(&g_ui_theme.screen, LV_OPA_COVER);

    lv_style_init(&g_ui_theme.status);
    lv_style_set_text_color(&g_ui_theme.status, lv_color_hex(0x8a9099));
    lv_style_set_text_font(&g_ui_theme.status, &lv_font_montserrat_12);

    lv_style_init(&g_ui_theme.time);
    lv_style_set_text_color(&g_ui_theme.time, lv_color_white());
    lv_style_set_text_font(&g_ui_theme.time, &lv_font_montserrat_48);

    lv_style_init(&g_ui_theme.date);
    lv_style_set_text_color(&g_ui_theme.date, lv_color_hex(0xb7bdc7));
    lv_style_set_text_font(&g_ui_theme.date, &lv_font_montserrat_14);

    lv_style_init(&g_ui_theme.panel);
    lv_style_set_bg_color(&g_ui_theme.panel, lv_color_hex(0x101419));
    lv_style_set_bg_grad_color(&g_ui_theme.panel, lv_color_hex(0x171d25));
    lv_style_set_bg_grad_dir(&g_ui_theme.panel, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&g_ui_theme.panel, LV_OPA_COVER);
    lv_style_set_border_color(&g_ui_theme.panel, lv_color_hex(0x27313b));
    lv_style_set_border_width(&g_ui_theme.panel, 1);
    lv_style_set_radius(&g_ui_theme.panel, 8);
    lv_style_set_pad_all(&g_ui_theme.panel, 12);

    lv_style_init(&g_ui_theme.panel_alt);
    lv_style_set_bg_color(&g_ui_theme.panel_alt, lv_color_hex(0x111114));
    lv_style_set_bg_grad_color(&g_ui_theme.panel_alt, lv_color_hex(0x1c1714));
    lv_style_set_bg_grad_dir(&g_ui_theme.panel_alt, LV_GRAD_DIR_HOR);
    lv_style_set_bg_opa(&g_ui_theme.panel_alt, LV_OPA_COVER);
    lv_style_set_border_color(&g_ui_theme.panel_alt, lv_color_hex(0x3a3026));
    lv_style_set_border_width(&g_ui_theme.panel_alt, 1);
    lv_style_set_radius(&g_ui_theme.panel_alt, 8);
    lv_style_set_pad_all(&g_ui_theme.panel_alt, 12);

    lv_style_init(&g_ui_theme.title);
    lv_style_set_text_color(&g_ui_theme.title, lv_color_hex(0xe9edf2));
    lv_style_set_text_font(&g_ui_theme.title, &lv_font_montserrat_16);

    lv_style_init(&g_ui_theme.body);
    lv_style_set_text_color(&g_ui_theme.body, lv_color_hex(0xd8dee7));
    lv_style_set_text_font(&g_ui_theme.body, &lv_font_montserrat_14);

    lv_style_init(&g_ui_theme.muted);
    lv_style_set_text_color(&g_ui_theme.muted, lv_color_hex(0x8e96a3));
    lv_style_set_text_font(&g_ui_theme.muted, &lv_font_montserrat_12);

    lv_style_init(&g_ui_theme.temp);
    lv_style_set_text_color(&g_ui_theme.temp, lv_color_white());
    lv_style_set_text_font(&g_ui_theme.temp, &lv_font_montserrat_36);

    lv_style_init(&g_ui_theme.small);
    lv_style_set_text_color(&g_ui_theme.small, lv_color_hex(0xc7cdd6));
    lv_style_set_text_font(&g_ui_theme.small, &lv_font_montserrat_12);

    lv_style_init(&g_ui_theme.tiny);
    lv_style_set_text_color(&g_ui_theme.tiny, lv_color_hex(0x9ba3ae));
    lv_style_set_text_font(&g_ui_theme.tiny, &lv_font_montserrat_10);

    lv_style_init(&g_ui_theme.accent);
    lv_style_set_text_color(&g_ui_theme.accent, lv_color_hex(0x68d8ff));
    lv_style_set_text_font(&g_ui_theme.accent, &lv_font_montserrat_14);
}

