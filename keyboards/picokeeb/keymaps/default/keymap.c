// Copyright 2026 wbynghbr
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum picokeeb_layers {
    _BASE,
    _TKL,
    _FN
};

enum picokeeb_keycodes {
    PK_FN = SAFE_RANGE,
    PK_BL_TOG,
    PK_BL_UP,
    PK_BL_DOWN
};

static bool backlight_enabled = false;
static uint8_t backlight_value = 255;

#ifdef RGBLIGHT_ENABLE
static void update_picokeeb_leds(layer_state_t state) {
    led_t led_state = host_keyboard_led_state();

    if (led_state.caps_lock) {
        rgblight_sethsv_at(HSV_RED, 2);
    } else if (layer_state_cmp(state, _FN)) {
        rgblight_sethsv_at(HSV_GREEN, 2);
    } else if (layer_state_cmp(state, _TKL)) {
        rgblight_sethsv_at(HSV_BLUE, 2);
    } else {
        rgblight_sethsv_at(HSV_BLACK, 2);
    }

    if (backlight_enabled) {
        rgblight_sethsv_at(0, 0, backlight_value, 0);
        rgblight_sethsv_at(0, 0, backlight_value, 1);
    } else {
        rgblight_sethsv_at(HSV_BLACK, 0);
        rgblight_sethsv_at(HSV_BLACK, 1);
    }
}
#endif

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
        KC_LCTL, KC_LALT, KC_SPC,  KC_UP,   KC_LGUI, PK_FN,   KC_LSFT,
        KC_ESC,  KC_TAB,  KC_LEFT, KC_DOWN, KC_RGHT, KC_BSPC, KC_ENT,
        KC_GRV
    ),

    [_TKL] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
        KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS, KC_INS,  KC_HOME, KC_PGUP, KC_PSCR, KC_DEL,
        KC_CAPS, KC_QUOT, KC_TRNS, KC_TRNS, KC_TRNS, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_SCRL,
        KC_F11,  KC_F12,  KC_TRNS, KC_TRNS, KC_TRNS, KC_END,  KC_PGDN, KC_TRNS, KC_TRNS, KC_PAUS,
        KC_RCTL, KC_RALT, KC_TRNS, KC_TRNS, KC_APP,  PK_FN,   KC_RSFT,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS
    ),

    [_FN] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
        KC_F11,  KC_F12,  KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS, KC_INS,  KC_HOME, KC_PGUP,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_MPRV, KC_MPLY, KC_MNXT, KC_VOLD, KC_VOLU,
        KC_TRNS, KC_TRNS, KC_TRNS, PK_BL_UP, KC_TRNS, KC_TRNS, KC_TRNS,
        PK_BL_TOG, TG(_TKL), KC_HOME, PK_BL_DOWN, KC_END, KC_DEL, KC_TRNS,
        QK_BOOT
    )
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case PK_FN:
            if (record->event.pressed) {
                layer_on(_FN);
            } else {
                layer_off(_FN);
            }
#ifdef RGBLIGHT_ENABLE
            update_picokeeb_leds(layer_state);
#endif
            return false;
        case PK_BL_TOG:
            if (record->event.pressed) {
                backlight_enabled = !backlight_enabled;
#ifdef RGBLIGHT_ENABLE
                update_picokeeb_leds(layer_state);
#endif
            }
            return false;
        case PK_BL_UP:
            if (record->event.pressed) {
                backlight_enabled = true;
                backlight_value = backlight_value > 223 ? 255 : backlight_value + 32;
#ifdef RGBLIGHT_ENABLE
                update_picokeeb_leds(layer_state);
#endif
            }
            return false;
        case PK_BL_DOWN:
            if (record->event.pressed) {
                backlight_value = backlight_value < 32 ? 0 : backlight_value - 32;
                backlight_enabled = backlight_value > 0;
#ifdef RGBLIGHT_ENABLE
                update_picokeeb_leds(layer_state);
#endif
            }
            return false;
    }

    return true;
}

#ifdef RGBLIGHT_ENABLE
void keyboard_pre_init_user(void) {
    eeconfig_update_rgblight_default();
}

void keyboard_post_init_user(void) {
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    rgblight_set_effect_range(0, 2);
    update_picokeeb_leds(layer_state);
}

bool led_update_user(led_t led_state) {
    update_picokeeb_leds(layer_state);
    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    update_picokeeb_leds(state);
    return state;
}
#endif
