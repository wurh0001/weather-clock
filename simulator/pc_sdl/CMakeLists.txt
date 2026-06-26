cmake_minimum_required(VERSION 3.16)

project(weather_clock_simulator C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(LVGL_DIR
    "${CMAKE_CURRENT_LIST_DIR}/../../third_party/lvgl"
    CACHE PATH "Path to LVGL 8.x source tree"
)
set(LV_CONF_PATH
    "${CMAKE_CURRENT_LIST_DIR}/include/lv_conf.h"
    CACHE FILEPATH "Path to LVGL configuration"
    FORCE
)

find_program(SDL2_CONFIG sdl2-config REQUIRED)
execute_process(
    COMMAND ${SDL2_CONFIG} --cflags
    OUTPUT_VARIABLE SDL2_CFLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
execute_process(
    COMMAND ${SDL2_CONFIG} --libs
    OUTPUT_VARIABLE SDL2_LIBS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
separate_arguments(SDL2_CFLAGS)
separate_arguments(SDL2_LIBS)

add_subdirectory(${LVGL_DIR} ${CMAKE_BINARY_DIR}/lvgl)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../../components/ui ${CMAKE_BINARY_DIR}/weather_ui)

add_executable(weather_clock_sim
    src/main.c
)

target_include_directories(weather_clock_sim PRIVATE
    include
)

target_compile_options(weather_clock_sim PRIVATE
    ${SDL2_CFLAGS}
)

target_link_libraries(weather_clock_sim PRIVATE
    weather_ui
    lvgl
    ${SDL2_LIBS}
)
