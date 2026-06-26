add_library(weather_ui STATIC
    src/ui_app.c
    src/ui_forecast.c
    src/ui_hourly.c
    src/ui_metrics.c
    src/ui_status_bar.c
    src/ui_theme.c
    src/ui_weather_card.c
    src/ui_widgets.c
)

target_include_directories(weather_ui PUBLIC
    include
)

target_link_libraries(weather_ui PUBLIC
    lvgl
)
