#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>
#include "lvgl.h"
#include "ui/ui_app.h"

#define LCD_H_RES 410
#define LCD_V_RES 502
#define DRAW_BUF_LINES 50
#define DEFAULT_WINDOW_SCALE 0.4f

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static uint16_t framebuffer[LCD_H_RES * LCD_V_RES];
static int window_w = LCD_H_RES;
static int window_h = LCD_V_RES;
static int renderer_w = LCD_H_RES;
static int renderer_h = LCD_V_RES;

static bool mouse_pressed;
static int16_t mouse_x;
static int16_t mouse_y;

static void simulator_flush(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_p)
{
    (void)drv;

    int32_t x1 = area->x1 < 0 ? 0 : area->x1;
    int32_t y1 = area->y1 < 0 ? 0 : area->y1;
    int32_t x2 = area->x2 >= LCD_H_RES ? LCD_H_RES - 1 : area->x2;
    int32_t y2 = area->y2 >= LCD_V_RES ? LCD_V_RES - 1 : area->y2;

    for (int32_t y = y1; y <= y2; y++) {
        uint16_t *dst = &framebuffer[y * LCD_H_RES + x1];
        const lv_color_t *src = color_p + (y - area->y1) * lv_area_get_width(area) + (x1 - area->x1);
        for (int32_t x = x1; x <= x2; x++) {
            *dst++ = src++->full;
        }
    }

    SDL_UpdateTexture(texture, NULL, framebuffer, LCD_H_RES * sizeof(uint16_t));
    SDL_RenderClear(renderer);
    SDL_Rect dst = {
        .x = 0,
        .y = 0,
        .w = renderer_w,
        .h = renderer_h,
    };
    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_RenderPresent(renderer);

    lv_disp_flush_ready(drv);
}

static void simulator_mouse_read(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
    (void)drv;

    data->point.x = (int32_t)mouse_x * LCD_H_RES / window_w;
    data->point.y = (int32_t)mouse_y * LCD_V_RES / window_h;
    data->state = mouse_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

static bool simulator_sdl_init(void)
{
    const char *scale_env = getenv("WEATHER_CLOCK_SIM_SCALE");
    float window_scale = scale_env ? strtof(scale_env, NULL) : DEFAULT_WINDOW_SCALE;
    if (window_scale <= 0.1f) {
        window_scale = DEFAULT_WINDOW_SCALE;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow(
        "Weather Clock LVGL Simulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        (int)(LCD_H_RES * window_scale),
        (int)(LCD_V_RES * window_scale),
        SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI
    );
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        return false;
    }

    SDL_GetWindowSize(window, &window_w, &window_h);
    SDL_GetRendererOutputSize(renderer, &renderer_w, &renderer_h);

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGB565,
        SDL_TEXTUREACCESS_STREAMING,
        LCD_H_RES,
        LCD_V_RES
    );
    if (!texture) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

static void simulator_poll_events(bool *running)
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT:
            *running = false;
            break;
        case SDL_MOUSEBUTTONDOWN:
            if (event.button.button == SDL_BUTTON_LEFT) {
                mouse_pressed = true;
                mouse_x = event.button.x;
                mouse_y = event.button.y;
            }
            break;
        case SDL_MOUSEBUTTONUP:
            if (event.button.button == SDL_BUTTON_LEFT) {
                mouse_pressed = false;
                mouse_x = event.button.x;
                mouse_y = event.button.y;
            }
            break;
        case SDL_MOUSEMOTION:
            mouse_x = event.motion.x;
            mouse_y = event.motion.y;
            break;
        case SDL_WINDOWEVENT:
            if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                window_w = event.window.data1;
                window_h = event.window.data2;
                SDL_GetRendererOutputSize(renderer, &renderer_w, &renderer_h);
            }
            break;
        default:
            break;
        }
    }
}

int main(void)
{
    if (!simulator_sdl_init()) {
        return 1;
    }

    lv_init();

    static lv_color_t draw_buf_1[LCD_H_RES * DRAW_BUF_LINES];
    static lv_color_t draw_buf_2[LCD_H_RES * DRAW_BUF_LINES];
    static lv_disp_draw_buf_t draw_buf;
    lv_disp_draw_buf_init(&draw_buf, draw_buf_1, draw_buf_2, LCD_H_RES * DRAW_BUF_LINES);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = LCD_H_RES;
    disp_drv.ver_res = LCD_V_RES;
    disp_drv.flush_cb = simulator_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_t *disp = lv_disp_drv_register(&disp_drv);

    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.disp = disp;
    indev_drv.read_cb = simulator_mouse_read;
    lv_indev_drv_register(&indev_drv);

    ui_app_init();

    bool running = true;
    uint32_t last_tick = SDL_GetTicks();
    while (running) {
        simulator_poll_events(&running);

        uint32_t now = SDL_GetTicks();
        lv_tick_inc(now - last_tick);
        last_tick = now;

        lv_timer_handler();
        SDL_Delay(5);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
