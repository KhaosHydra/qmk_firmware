/* Copyright 2022 DOIO
 * Copyright 2022 HorrorTroll <https://github.com/HorrorTroll>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

// OLED animation
#include "lib/layer_status/layer_status.h"

// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.

void keyboard_post_init_user(void) {
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
    rgb_matrix_sethsv_noeeprom(0, 255, 120);  // red, moderate brightness
}

enum layer_names {
    _BASE,
    _FN,
    _FN1,
    _FN2
};

// enum layer_keycodes { };

enum custom_keycodes {
    ALT_TAB = SAFE_RANGE,
    ALT_STAB,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/*
       ┌───┬───┬───┬───┐   ┌───┐ ┌───┐
       │ / │ * │ - │ + │   │Mut│ │TO1│
       ├───┼───┼───┼───┤   └───┘ └───┘
       │ 7 │ 8 │ 9 │Ent│
       ├───┼───┼───┼───┤
       │ 4 │ 5 │ 6 │ . │      ┌───┐
       ├───┼───┼───┼───┤      │NUM│
       │ 1 │ 2 │ 3 │ 0 │      └───┘
       └───┴───┴───┴───┘
*/
    /*  Row:       0        1        2        3        4       */
    [_BASE] = LAYOUT(
                KC_PSLS, KC_PAST, KC_PMNS, KC_PPLS, KC_MUTE,
                KC_P7,   KC_P8,   KC_P9,   KC_PENT, TO(_FN),
                KC_P4,   KC_P5,   KC_P6,   KC_PDOT, KC_NUM,
                KC_P1,   KC_P2,   KC_P3,   KC_P0
            ),

/*
       ┌───┬───┬───┬───┐   ┌───┐ ┌───┐
       │   │   │   │   │   │   │ │TO2│
       ├───┼───┼───┼───┤   └───┘ └───┘
       │   │   │   │   │
       ├───┼───┼───┼───┤
       │   │   │   │   │      ┌───┐
       ├───┼───┼───┼───┤      │   │
       │   │   │   │   │      └───┘
       └───┴───┴───┴───┘
*/
    /*  Row:       0        1        2        3        4       */
    [_FN] = LAYOUT(
                RM_TOGG, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  TO(_FN1),
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
            ),

/*
       ┌───┬───┬───┬───┐   ┌───┐ ┌───┐
       │   │   │   │   │   │   │ │TO3│
       ├───┼───┼───┼───┤   └───┘ └───┘
       │   │   │   │   │
       ├───┼───┼───┼───┤
       │   │   │   │   │      ┌───┐
       ├───┼───┼───┼───┤      │   │
       │   │   │   │   │      └───┘
       └───┴───┴───┴───┘
*/
    /*  Row:       0        1        2        3        4       */
    [_FN1] = LAYOUT(
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, TO(_FN2),
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
            ),

/*
       ┌───┬───┬───┬───┐   ┌───┐ ┌───┐
       │   │   │   │   │   │   │ │TO0│
       ├───┼───┼───┼───┤   └───┘ └───┘
       │   │   │   │   │
       ├───┼───┼───┼───┤
       │   │   │   │   │      ┌───┐
       ├───┼───┼───┼───┤      │   │
       │   │   │   │   │      └───┘
       └───┴───┴───┴───┘
*/
    /*  Row:       0        1        2        3        4        */
    [_FN2] = LAYOUT(
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, TO(_BASE),
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
            ),
};

#ifdef OLED_ENABLE
    bool oled_task_user(void) {
        render_layer_status();

        return true;
    }
#endif


#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(ALT_STAB, ALT_TAB),ENCODER_CCW_CW(MS_WHLD, MS_WHLU) },
    [_FN]   = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_FN1]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_FN2]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
};
#endif

// // ============================================================
// // Alt-Tab / Alt-Shift-Tab handling for the encoder.
// // Holds Alt down across multiple encoder turns so the switcher
// // UI stays open, and releases Alt automatically after a short
// // pause (committing the selection), instead of tapping Alt+Tab
// // once per turn (which only bounces between the last 2 apps).
// // ============================================================
// static uint16_t alt_tab_timer = 0;
// static bool alt_tab_active = false;
 
// bool process_record_user(uint16_t keycode, keyrecord_t *record) {
//     switch (keycode) {
//         case ALT_TAB:
//             if (record->event.pressed) {
//                 if (!alt_tab_active) {
//                     alt_tab_active = true;
//                     register_code(KC_LALT);
//                 }
//                 alt_tab_timer = timer_read();
//                 register_code(KC_TAB);
//             } else {
//                 unregister_code(KC_TAB);
//             }
//             return false;
 
//         case ALT_STAB:
//             if (record->event.pressed) {
//                 if (!alt_tab_active) {
//                     alt_tab_active = true;
//                     register_code(KC_LALT);
//                 }
//                 alt_tab_timer = timer_read();
//                 register_code(KC_LSFT);
//                 register_code(KC_TAB);
//             } else {
//                 unregister_code(KC_TAB);
//                 unregister_code(KC_LSFT);
//             }
//             return false;

//     }
//     return true;
// }
 
// // Timer for how long screen change shows for ALT+TAB or ALT+SHIFT+TAB
// void matrix_scan_user(void) {
//     if (alt_tab_active && timer_elapsed(alt_tab_timer) > 800) {
//         unregister_code(KC_LALT);
//         alt_tab_active = false;
//     }
// }

