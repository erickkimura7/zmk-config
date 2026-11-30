/*
 * Custom OLED status screen (SSD1306 128x32, left/central half).
 *
 * Portrait (default, CONFIG_ZMK_STATUS_SCREEN_PORTRAIT): read with the OLED
 * standing up. Four 32x32 blocks, top to bottom:
 *     ᛒ 2  /  Mac|Win    profile number + current mode (Mac layer on/off)
 *     PC ✓ /  Base|Lwr.. host connected (USB: "USB", empty profile: "?") +
 *                        active layer
 *     E    /  87%        left battery
 *     D    /  64% | ✕    right battery, ✕ = right half not connected
 *
 * LVGL's own sw rotation cannot be used here: the mono SSD1306 driver packs
 * 8 pixels per byte through set_px_cb, while LVGL rotates the draw buffer as
 * one lv_color_t per pixel. Instead each block is drawn on a square canvas and
 * rotated with lv_canvas_transform, like ZMK's nice!view screen does.
 *
 * Landscape (CONFIG_ZMK_STATUS_SCREEN_PORTRAIT=n): two text lines.
 *
 * ZMK raises a peripheral battery event with 0% when the right half
 * disconnects, so 0 is shown as "not connected".
 */

#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <lvgl.h>

#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>
#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/battery.h>

/* ---------------------------------------------------------------- state */

struct out_state {
    enum zmk_transport transport;
    uint8_t profile;
    bool connected;
    bool bonded;
    bool mac;            /* Mac layer active (profile 2 or manual toggle) */
    const char *layer;   /* NULL = base layer */
};

/* Layer numbers must match config/corne.keymap */
#define L_MAC 1
#define L_LOWER 2
#define L_RAISE 3
#define L_MAC_LOWER 4
#define L_ADJUST 5

static const char *layer_label(void) {
    if (zmk_keymap_layer_active(L_ADJUST)) {
        return "Adj";
    }
    if (zmk_keymap_layer_active(L_RAISE)) {
        return "Rse";
    }
    if (zmk_keymap_layer_active(L_LOWER) || zmk_keymap_layer_active(L_MAC_LOWER)) {
        return "Lwr";
    }
    return NULL;
}

struct bat_state {
    uint8_t left;
    uint8_t right;
};

static struct out_state out_get(const zmk_event_t *eh) {
    struct zmk_endpoint_instance ep = zmk_endpoints_selected();
    return (struct out_state){
        .transport = ep.transport,
        .profile = zmk_ble_active_profile_index(),
        .connected = zmk_ble_active_profile_is_connected(),
        .bonded = !zmk_ble_active_profile_is_open(),
        .mac = zmk_keymap_layer_active(L_MAC),
        .layer = layer_label(),
    };
}

static uint8_t right_soc;

static struct bat_state bat_get(const zmk_event_t *eh) {
    const struct zmk_peripheral_battery_state_changed *pev =
        eh ? as_zmk_peripheral_battery_state_changed(eh) : NULL;
    if (pev) {
        right_soc = pev->state_of_charge;
    }
    return (struct bat_state){.left = zmk_battery_state_of_charge(), .right = right_soc};
}

static __attribute__((unused)) const char *profile_name(uint8_t index) {
    switch (index) {
    case 0:
        return "Win";
    case 1:
        return "Mac";
    default:
        return "";
    }
}

#if IS_ENABLED(CONFIG_ZMK_STATUS_SCREEN_PORTRAIT)

/* --------------------------------------------------------- portrait mode */

#define SQ 32
#define NSQ 4

/* The Corne devicetree sets "inversion-on" on the SSD1306, so LVGL "white" is
 * a DARK pixel and "black" is a LIT one. Lit text on a dark background reads
 * better and saves power (OLED current grows with the number of lit pixels). */
#define FG (IS_ENABLED(CONFIG_ZMK_STATUS_SCREEN_INVERT) ? lv_color_white() : lv_color_black())
#define BG (IS_ENABLED(CONFIG_ZMK_STATUS_SCREEN_INVERT) ? lv_color_black() : lv_color_white())
#define ANGLE (IS_ENABLED(CONFIG_ZMK_STATUS_SCREEN_ROTATE_270) ? 2700 : 900)

static lv_obj_t *squares[NSQ];
static lv_color_t sqbuf[NSQ][SQ * SQ];

static void rotate_square(lv_obj_t *canvas, lv_color_t *buf, bool lit) {
    static lv_color_t tmp[SQ * SQ];
    memcpy(tmp, buf, sizeof(tmp));
    lv_img_dsc_t img = {0};
    img.data = (void *)tmp;
    img.header.cf = LV_IMG_CF_TRUE_COLOR;
    img.header.w = SQ;
    img.header.h = SQ;
    lv_canvas_fill_bg(canvas, lit ? FG : BG, LV_OPA_COVER);
    lv_canvas_transform(canvas, &img, ANGLE, LV_IMG_ZOOM_NONE, -1, 0, SQ / 2, SQ / 2, false);
}

static void draw_square_ex(int i, const char *line1, const char *line2, bool lit) {
    lv_obj_t *c = squares[i];
    lv_canvas_fill_bg(c, lit ? FG : BG, LV_OPA_COVER);
    lv_draw_label_dsc_t dsc;
    lv_draw_label_dsc_init(&dsc);
    dsc.color = lit ? BG : FG;
    dsc.font = &lv_font_montserrat_12;
    dsc.align = LV_TEXT_ALIGN_CENTER;
    lv_canvas_draw_text(c, 0, 1, SQ, &dsc, line1);
    lv_canvas_draw_text(c, 0, 17, SQ, &dsc, line2);
    rotate_square(c, sqbuf[i], lit);
}

static void draw_square(int i, const char *line1, const char *line2) {
    draw_square_ex(i, line1, line2, false);
}

static void out_update(struct out_state s) {
    char a[12], b[12];
    const char *mode = s.mac ? "Mac" : "Win";
    if (s.transport == ZMK_TRANSPORT_USB) {
        draw_square(0, LV_SYMBOL_USB, mode);
        snprintf(b, sizeof(b), "USB");
    } else {
        snprintf(a, sizeof(a), LV_SYMBOL_BLUETOOTH " %u", s.profile + 1);
        draw_square(0, a, mode);
        snprintf(b, sizeof(b), "PC %s",
                 !s.bonded ? "?" : (s.connected ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE));
    }
    /* Only the text changes with the layer; a lit block was hard to read and
     * wasted power (see ZMK_STATUS_SCREEN_LAYER_HIGHLIGHT to turn it back on). */
    draw_square_ex(1, b, s.layer ? s.layer : "Base",
                   IS_ENABLED(CONFIG_ZMK_STATUS_SCREEN_LAYER_HIGHLIGHT) && s.layer != NULL);
}

static void bat_update(struct bat_state s) {
    char l[8], r[8];
    snprintf(l, sizeof(l), "%u%%", s.left);
    draw_square(2, "E", l);
    if (s.right == 0) {
        draw_square(3, "D", LV_SYMBOL_CLOSE);
    } else {
        snprintf(r, sizeof(r), "%u%%", s.right);
        draw_square(3, "D", r);
    }
}

static void create_widgets(lv_obj_t *screen) {
    lv_obj_set_style_bg_color(screen, BG, LV_PART_MAIN);
    for (int i = 0; i < NSQ; i++) {
        squares[i] = lv_canvas_create(screen);
        lv_canvas_set_buffer(squares[i], sqbuf[i], SQ, SQ, LV_IMG_CF_TRUE_COLOR);
        /* Rotated 90° clockwise the text's "up" points to the physical right,
         * so the first (top) block goes on the right; 270° mirrors that. */
        int slot = IS_ENABLED(CONFIG_ZMK_STATUS_SCREEN_ROTATE_270) ? i : (NSQ - 1 - i);
        lv_obj_align(squares[i], LV_ALIGN_TOP_LEFT, slot * SQ, 0);
    }
}

#else

/* -------------------------------------------------------- landscape mode */

static lv_obj_t *line_top;
static lv_obj_t *line_bottom;

static void out_update(struct out_state s) {
    char text[40];
    if (s.transport == ZMK_TRANSPORT_USB) {
        snprintf(text, sizeof(text), LV_SYMBOL_USB " USB");
    } else if (!s.bonded) {
        snprintf(text, sizeof(text), LV_SYMBOL_BLUETOOTH " %u %s  parear", s.profile + 1,
                 profile_name(s.profile));
    } else {
        snprintf(text, sizeof(text), LV_SYMBOL_BLUETOOTH " %u %s %s %s", s.profile + 1,
                 s.mac ? "Mac" : "Win", s.connected ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE,
                 s.layer ? s.layer : "");
    }
    lv_label_set_text(line_top, text);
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

static void create_widgets(lv_obj_t *screen) {
    line_top = lv_label_create(screen);
    lv_obj_set_style_text_font(line_top, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(line_top, LV_ALIGN_TOP_LEFT, 0, 0);

    line_bottom = lv_label_create(screen);
    lv_obj_set_style_text_font(line_bottom, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(line_bottom, LV_ALIGN_BOTTOM_LEFT, 0, 0);
}

#endif

/* ------------------------------------------------------ listeners/screen */

ZMK_DISPLAY_WIDGET_LISTENER(scr_out, struct out_state, out_update, out_get)
ZMK_SUBSCRIPTION(scr_out, zmk_endpoint_changed);
/* also raised when the active profile connects or disconnects */
ZMK_SUBSCRIPTION(scr_out, zmk_ble_active_profile_changed);
ZMK_SUBSCRIPTION(scr_out, zmk_layer_state_changed);

ZMK_DISPLAY_WIDGET_LISTENER(scr_bat, struct bat_state, bat_update, bat_get)
ZMK_SUBSCRIPTION(scr_bat, zmk_battery_state_changed);
ZMK_SUBSCRIPTION(scr_bat, zmk_peripheral_battery_state_changed);

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);
    create_widgets(screen);
    scr_out_init();
    scr_bat_init();
    return screen;
}
