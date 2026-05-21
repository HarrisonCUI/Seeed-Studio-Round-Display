#include <Arduino.h>
#include <lvgl.h>

#include "round_display_port.h"

namespace {

struct DemoUi {
  lv_obj_t* action_card = nullptr;
  lv_obj_t* action_label = nullptr;
  lv_obj_t* status_label = nullptr;
  lv_obj_t* value_label = nullptr;
  lv_obj_t* progress_arc = nullptr;
  lv_obj_t* slider = nullptr;
  bool active = false;
};

DemoUi g_demo_ui;

void update_action_card() {
  if (g_demo_ui.action_card == nullptr || g_demo_ui.action_label == nullptr ||
      g_demo_ui.status_label == nullptr) {
    return;
  }

  if (g_demo_ui.active) {
    lv_obj_set_style_bg_color(g_demo_ui.action_card, lv_color_hex(0x1D7AF2), 0);
    lv_obj_set_style_bg_opa(g_demo_ui.action_card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(g_demo_ui.action_card, lv_color_hex(0xBDE6FF), 0);
    lv_label_set_text(g_demo_ui.action_label, "Tapped");
    lv_label_set_text(g_demo_ui.status_label, "Status: Active");
  } else {
    lv_obj_set_style_bg_color(g_demo_ui.action_card, lv_color_hex(0x0E2948), 0);
    lv_obj_set_style_bg_opa(g_demo_ui.action_card, LV_OPA_70, 0);
    lv_obj_set_style_border_color(g_demo_ui.action_card, lv_color_hex(0xB7F0FF), 0);
    lv_label_set_text(g_demo_ui.action_label, "Tap Me");
    lv_label_set_text(g_demo_ui.status_label, "Status: Idle");
  }
}

void update_progress(int value) {
  if (g_demo_ui.progress_arc == nullptr || g_demo_ui.value_label == nullptr) {
    return;
  }

  lv_arc_set_value(g_demo_ui.progress_arc, value);
  lv_label_set_text_fmt(g_demo_ui.value_label, "%d%%", value);
}

void on_action_card_event(lv_event_t* event) {
  if (lv_event_get_code(event) != LV_EVENT_CLICKED) {
    return;
  }

  g_demo_ui.active = !g_demo_ui.active;
  update_action_card();
}

void on_slider_event(lv_event_t* event) {
  if (lv_event_get_code(event) != LV_EVENT_VALUE_CHANGED) {
    return;
  }

  lv_obj_t* slider = lv_event_get_target(event);
  update_progress(lv_slider_get_value(slider));
}

void create_home_screen() {
  lv_obj_t* screen = round_display_port::screen();
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x123A66), 0);
  lv_obj_set_style_text_color(screen, lv_color_hex(0xF4FAFF), 0);
  lv_obj_set_style_pad_all(screen, 0, 0);
  lv_obj_set_style_border_width(screen, 0, 0);
  lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* root = lv_obj_create(screen);
  lv_obj_set_size(root, round_display_port::width(), round_display_port::height());
  lv_obj_center(root);
  lv_obj_set_style_radius(root, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_clip_corner(root, true, 0);
  lv_obj_set_style_bg_color(root, lv_color_hex(0x1E4F86), 0);
  lv_obj_set_style_border_width(root, 0, 0);
  lv_obj_set_style_pad_all(root, 0, 0);
  lv_obj_clear_flag(root, LV_OBJ_FLAG_SCROLLABLE);

  g_demo_ui.progress_arc = lv_arc_create(root);
  lv_obj_set_size(g_demo_ui.progress_arc, 208, 208);
  lv_obj_center(g_demo_ui.progress_arc);
  lv_arc_set_range(g_demo_ui.progress_arc, 0, 100);
  lv_arc_set_bg_angles(g_demo_ui.progress_arc, 135, 405);
  lv_arc_set_rotation(g_demo_ui.progress_arc, 0);
  lv_obj_remove_style(g_demo_ui.progress_arc, nullptr, LV_PART_KNOB);
  lv_obj_clear_flag(g_demo_ui.progress_arc, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_style_arc_width(g_demo_ui.progress_arc, 12, LV_PART_MAIN);
  lv_obj_set_style_arc_opa(g_demo_ui.progress_arc, LV_OPA_30, LV_PART_MAIN);
  lv_obj_set_style_arc_color(g_demo_ui.progress_arc, lv_color_hex(0x9EE2FF), LV_PART_MAIN);
  lv_obj_set_style_arc_width(g_demo_ui.progress_arc, 14, LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(g_demo_ui.progress_arc, lv_color_hex(0x52D7FF), LV_PART_INDICATOR);

  g_demo_ui.action_card = lv_btn_create(root);
  lv_obj_set_size(g_demo_ui.action_card, 138, 84);
  lv_obj_align(g_demo_ui.action_card, LV_ALIGN_CENTER, 0, -22);
  lv_obj_set_style_radius(g_demo_ui.action_card, 24, 0);
  lv_obj_set_style_border_width(g_demo_ui.action_card, 1, 0);
  lv_obj_set_style_shadow_width(g_demo_ui.action_card, 0, 0);
  lv_obj_add_event_cb(g_demo_ui.action_card, on_action_card_event, LV_EVENT_CLICKED, nullptr);

  g_demo_ui.action_label = lv_label_create(g_demo_ui.action_card);
  lv_obj_center(g_demo_ui.action_label);
  lv_obj_set_style_text_font(g_demo_ui.action_label, &lv_font_montserrat_14, 0);

  g_demo_ui.status_label = lv_label_create(root);
  lv_obj_align(g_demo_ui.status_label, LV_ALIGN_CENTER, 0, 30);
  lv_obj_set_style_text_color(g_demo_ui.status_label, lv_color_hex(0xD8F6FF), 0);

  lv_obj_t* title = lv_label_create(root);
  lv_label_set_text(title, "Touch Demo");
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 28);

  lv_obj_t* hint = lv_label_create(root);
  lv_label_set_text(hint, "Tap center and drag below");
  lv_obj_align(hint, LV_ALIGN_TOP_MID, 0, 52);
  lv_obj_set_style_text_color(hint, lv_color_hex(0xB7F0FF), 0);

  g_demo_ui.value_label = lv_label_create(root);
  lv_obj_align(g_demo_ui.value_label, LV_ALIGN_CENTER, 0, 62);
  lv_obj_set_style_text_font(g_demo_ui.value_label, &lv_font_montserrat_14, 0);

  g_demo_ui.slider = lv_slider_create(root);
  lv_obj_set_width(g_demo_ui.slider, 148);
  lv_obj_align(g_demo_ui.slider, LV_ALIGN_BOTTOM_MID, 0, -36);
  lv_slider_set_range(g_demo_ui.slider, 0, 100);
  lv_slider_set_value(g_demo_ui.slider, 65, LV_ANIM_OFF);
  lv_obj_set_style_bg_color(g_demo_ui.slider, lv_color_hex(0x0E2948), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_demo_ui.slider, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_demo_ui.slider, lv_color_hex(0x56D5FF), LV_PART_INDICATOR);
  lv_obj_set_style_bg_color(g_demo_ui.slider, lv_color_hex(0xF4FAFF), LV_PART_KNOB);
  lv_obj_set_style_pad_all(g_demo_ui.slider, 4, LV_PART_KNOB);
  lv_obj_add_event_cb(g_demo_ui.slider, on_slider_event, LV_EVENT_VALUE_CHANGED, nullptr);

  update_action_card();
  update_progress(lv_slider_get_value(g_demo_ui.slider));
}

}  // namespace

void setup() {
  round_display_port::Config config;
  config.rotation = 0;
  config.backlight = 255;
  round_display_port::begin(config);
  create_home_screen();
}

void loop() {
  round_display_port::loop();
}
