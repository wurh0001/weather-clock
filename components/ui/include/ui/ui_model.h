#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    int16_t temperature_c;
    uint8_t humidity;
    const char *city;
    const char *weather;
    bool wifi_connected;
} ui_model_t;

