/*
 * Custom OLED status screen (SSD1306 128x32, left/central half).
 *
 *   line 1:  <bt> 2 Mac   PC ✓      profile number + name, host connection
 *            <usb> USB              when the output is USB
 *   line 2:  E 87%   D 64%          battery of the left (E) and right (D) half
 *            E 87%   D ✕            right half not connected
 *
 * ZMK raises a peripheral battery event with 0% when the right half
 * disconnects, so 0 is shown as "not connected".
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <lvgl.h>

#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/peripheral_battery_state_changed.h>
#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/battery.h>

static lv_obj_t *line_top;
static lv_obj_t *line_bottom;

/* ---- line 1: profile and host connection ---- */

struct out_state {
    enum zmk_transport transport;
    uint8_t profile;
    bool connected;
    bool bonded;
};

static struct out_state out_get(const zmk_event_t *eh) {
    struct zmk_endpoint_instance ep = zmk_endpoints_selected();
    return (struct out_state){
        .transport = ep.transport,
        .profile = zmk_ble_active_profile_index(),
        .connected = zmk_ble_active_profile_is_connected(),
        .bonded = !zmk_ble_active_profile_is_open(),
    };
}

static const char *profile_name(uint8_t index) {
    switch (index) {
    case 0:
        return "Win";
    case 1:
        return "Mac";
    default:
        return "";
    }
}

static void out_update(struct out_state s) {
    char text[40];
    if (s.transport == ZMK_TRANSPORT_USB) {
        snprintf(text, sizeof(text), LV_SYMBOL_USB " USB");
    } else if (!s.bonded) {
        snprintf(text, sizeof(text), LV_SYMBOL_BLUETOOTH " %u %s  parear", s.profile + 1,
                 profile_name(s.profile));
    } else {
        snprintf(text, sizeof(text), LV_SYMBOL_BLUETOOTH " %u %s  PC %s", s.profile + 1,
                 profile_name(s.profile), s.connected ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE);
    }
    lv_label_set_text(line_top, text);
}

ZMK_DISPLAY_WIDGET_LISTENER(scr_out, struct out_state, out_update, out_get)
ZMK_SUBSCRIPTION(scr_out, zmk_endpoint_changed);
/* also raised when the active profile connects or disconnects */
ZMK_SUBSCRIPTION(scr_out, zmk_ble_active_profile_changed);

/* ---- line 2: battery of both halves ---- */

struct bat_state {
    uint8_t left;
    uint8_t right;
};

static uint8_t right_soc;

static struct bat_state bat_get(const zmk_event_t *eh) {
    const struct zmk_peripheral_battery_state_changed *pev =
        eh ? as_zmk_peripheral_battery_state_changed(eh) : NULL;
    if (pev) {
        right_soc = pev->state_of_charge;
    }
    return (struct bat_state){.left = zmk_battery_state_of_charge(), .right = right_soc};
}

static void bat_update(struct bat_state s) {
    char text[40];
    if (s.right == 0) {
        snprintf(text, sizeof(text), "E %u%%   D " LV_SYMBOL_CLOSE, s.left);
    } else {
        snprintf(text, sizeof(text), "E %u%%   D %u%%", s.left, s.right);
    }
    lv_label_set_text(line_bottom, text);
}

ZMK_DISPLAY_WIDGET_LISTENER(scr_bat, struct bat_state, bat_update, bat_get)
ZMK_SUBSCRIPTION(scr_bat, zmk_battery_state_changed);
ZMK_SUBSCRIPTION(scr_bat, zmk_peripheral_battery_state_changed);

/* ---- screen ---- */

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);

    line_top = lv_label_create(screen);
    lv_obj_set_style_text_font(line_top, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(line_top, LV_ALIGN_TOP_LEFT, 0, 0);

    line_bottom = lv_label_create(screen);
    lv_obj_set_style_text_font(line_bottom, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(line_bottom, LV_ALIGN_BOTTOM_LEFT, 0, 0);

    scr_out_init();
    scr_bat_init();
    return screen;
}
