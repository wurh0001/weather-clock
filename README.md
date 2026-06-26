# Weather Clock

Embedded weather clock project based on MCU, FreeRTOS, LVGL, and an AMOLED display.

The project is structured to share product UI and service logic between a PC simulator
and the target ESP32-S3 firmware.

#### 编译命令
```bash
# 编译 PC 模拟器
cd /Users/wuury/programing/projects/embed/weather_clock

cmake -S simulator/pc_sdl -B build/simulator

cmake --build build/simulator -j

WEATHER_CLOCK_SIM_SCALE=1 ./build/simulator/weather_clock_sim

```