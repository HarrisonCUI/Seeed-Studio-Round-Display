#include "round_display_port.h"

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Wire.h>

namespace round_display_port {
namespace {

constexpr uint16_t kDisplayWidth = 240;
constexpr uint16_t kDisplayHeight = 240;
constexpr uint8_t kLvglBufferRows = 20;
constexpr int kDisplayBacklightPin = D6;
constexpr int kDisplayBacklightChannel = 2;
constexpr int kTouchIrqPin = D7;
constexpr uint8_t kTouchI2cAddress = 0x2E;
constexpr uint8_t kTouchReadPointLen = 5;
constexpr uint8_t kTouchPressedMarker = 0x01;

TFT_eSPI g_tft;
lv_disp_draw_buf_t g_draw_buf;
lv_color_t g_draw_buffer[kDisplayWidth * kLvglBufferRows];
bool g_started = false;
bool g_touch_available = false;
uint8_t g_rotation = 0;
uint32_t g_last_lvgl_ms = 0;
uint32_t g_last_touch_log_ms = 0;

void display_flush(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p) {
  const uint32_t width = area->x2 - area->x1 + 1;
  const uint32_t height = area->y2 - area->y1 + 1;

  g_tft.startWrite();
  g_tft.setAddrWindow(area->x1, area->y1, width, height);
  g_tft.pushColors(reinterpret_cast<uint16_t*>(&color_p->full), width * height, true);
  g_tft.endWrite();

  lv_disp_flush_ready(disp);
}

void touch_convert_xy(uint8_t* x, uint8_t* y) {
  uint8_t x_tmp = *x;
  uint8_t y_tmp = *y;
  uint8_t end_value = 0;

  for (uint8_t i = 1; i <= g_rotation; ++i) {
    x_tmp = *x;
    y_tmp = *y;
    end_value = (i % 2) ? kDisplayWidth : kDisplayHeight;
    *x = y_tmp;
    *y = end_value - x_tmp;
  }
}

bool i2c_device_present(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void log_i2c_scan() {
  Serial.println("[round_display_port] I2C scan start");

  bool found_device = false;
  for (uint8_t address = 1; address < 0x7F; ++address) {
    if (!i2c_device_present(address)) {
      continue;
    }

    found_device = true;
    Serial.printf("[round_display_port] I2C device found at 0x%02X\n", address);
  }

  if (!found_device) {
    Serial.println("[round_display_port] I2C scan found no devices");
  }
}

bool touch_is_pressed() {
  if (digitalRead(kTouchIrqPin) != LOW) {
    delay(1);
    if (digitalRead(kTouchIrqPin) != LOW) {
      return false;
    }
  }

  return true;
}

bool touch_get_xy(lv_coord_t* x, lv_coord_t* y) {
  if (!touch_is_pressed()) {
    return false;
  }

  uint8_t temp[kTouchReadPointLen] = {0};
  const uint8_t read_len = Wire.requestFrom((int)kTouchI2cAddress, (int)kTouchReadPointLen);

  if (read_len != kTouchReadPointLen) {
    return false;
  }

  for (uint8_t i = 0; i < read_len && Wire.available(); ++i) {
    temp[i] = Wire.read();
  }

  if (temp[0] != kTouchPressedMarker) {
    return false;
  }

  touch_convert_xy(&temp[2], &temp[4]);
  *x = temp[2];
  *y = temp[4];
  const uint32_t now = millis();
  if (now - g_last_touch_log_ms >= 150) {
    Serial.printf("[round_display_port] touch x=%d y=%d\n", *x, *y);
    g_last_touch_log_ms = now;
  }
  return true;
}

void touch_read(lv_indev_drv_t* indev_driver, lv_indev_data_t* data) {
  LV_UNUSED(indev_driver);
  static lv_coord_t last_x = 0;
  static lv_coord_t last_y = 0;
  lv_coord_t x = 0;
  lv_coord_t y = 0;

  if (touch_get_xy(&x, &y)) {
    last_x = x;
    last_y = y;
    data->state = LV_INDEV_STATE_PR;
  } else {
    data->state = LV_INDEV_STATE_REL;
  }

  data->point.x = last_x;
  data->point.y = last_y;
}

}  // namespace

bool begin(const Config& config) {
  if (g_started) {
    return true;
  }

  g_rotation = config.rotation;

  Serial.begin(115200);
  delay(50);
  Serial.println();
  Serial.println("[round_display_port] Boot");
  Serial.printf("[round_display_port] touch_i2c_hz=%lu\n", (unsigned long)config.touch_i2c_hz);

  pinMode(kTouchIrqPin, INPUT_PULLUP);
  pinMode(D0, OUTPUT);
  digitalWrite(D0, LOW);
  delay(20);
  digitalWrite(D0, HIGH);
  delay(100);

  Wire.begin(SDA, SCL, config.touch_i2c_hz);
  log_i2c_scan();
  g_touch_available = i2c_device_present(kTouchI2cAddress);
  if (g_touch_available) {
    Serial.printf("[round_display_port] Touch detected at 0x%02X\n", kTouchI2cAddress);
  } else {
    Serial.printf("[round_display_port] Touch not detected at 0x%02X, skip touch input\n", kTouchI2cAddress);
  }

  ledcSetup(kDisplayBacklightChannel, 5000, 8);
  ledcAttachPin(kDisplayBacklightPin, kDisplayBacklightChannel);
  set_backlight(config.backlight);

  lv_init();
  g_tft.init();
  g_tft.setRotation(g_rotation);
  g_tft.fillScreen(g_tft.color565(0x10, 0x30, 0x58));
  g_tft.setTextWrap(false);

  lv_disp_draw_buf_init(&g_draw_buf, g_draw_buffer, nullptr, kDisplayWidth * kLvglBufferRows);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = kDisplayWidth;
  disp_drv.ver_res = kDisplayHeight;
  disp_drv.flush_cb = display_flush;
  disp_drv.draw_buf = &g_draw_buf;
  lv_disp_drv_register(&disp_drv);

  if (g_touch_available) {
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touch_read;
    lv_indev_drv_register(&indev_drv);
  }

  g_last_lvgl_ms = millis();
  g_started = true;
  return true;
}

void loop() {
  if (!g_started) {
    return;
  }

  const uint32_t now = millis();
  const uint32_t delta = now - g_last_lvgl_ms;
  if (delta > 0) {
    lv_tick_inc(delta);
    g_last_lvgl_ms = now;
  }

  lv_timer_handler();
  delay(5);
}

void set_backlight(uint8_t value) {
  ledcWrite(kDisplayBacklightChannel, value);
}

lv_obj_t* screen() {
  return lv_scr_act();
}

uint16_t width() {
  return kDisplayWidth;
}

uint16_t height() {
  return kDisplayHeight;
}

}  // namespace round_display_port
