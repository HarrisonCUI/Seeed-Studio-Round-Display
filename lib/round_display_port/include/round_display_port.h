#pragma once

#include <Arduino.h>
#include <lvgl.h>

namespace round_display_port {

struct Config {
  uint8_t rotation = 0;
  uint8_t backlight = 255;
  uint32_t touch_i2c_hz = 100000;
};

bool begin(const Config& config = Config());
void loop();
void set_backlight(uint8_t value);
lv_obj_t* screen();
uint16_t width();
uint16_t height();

}  // namespace round_display_port
