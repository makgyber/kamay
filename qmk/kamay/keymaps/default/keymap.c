// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#define _ALPHA1 0
#define _ALPHA2 1
#define _NUM 2
#define _NAV 3
#define _SYM 4
#define _MACRO 5
#define _FN 6

enum custom_keycodes {
  QWERTY = SAFE_RANGE,
  SS_JON,
  SS_ARROW,
  SS_DARROW
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SS_JON:
            if (record->event.pressed) {
                SEND_STRING("jon");
            }
            return false;
        case SS_ARROW:
            if (record->event.pressed) {
                SEND_STRING("->");
            }
            return false;
        case SS_DARROW:
            if (record->event.pressed) {
                SEND_STRING("=>");
            }
            return false;
    }

    return true;
}

const rgblight_segment_t PROGMEM red_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_RED}
);

const rgblight_segment_t PROGMEM blue_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_BLUE}
);
const rgblight_segment_t PROGMEM green_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_GREEN}
);
const rgblight_segment_t PROGMEM orange_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_ORANGE}
);
const rgblight_segment_t PROGMEM cyan_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_CYAN}
);
const rgblight_segment_t PROGMEM purple_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_PURPLE}
);
const rgblight_segment_t PROGMEM yellow_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_YELLOW}
);

const rgblight_segment_t PROGMEM off_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, 0, 0, 0}
);


const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    off_layer,
    cyan_layer,
    green_layer,
    orange_layer,
    red_layer,
    blue_layer,
    purple_layer,
    yellow_layer
);

void keyboard_post_init_user(void) {
    // Enable the LED layers
    rgblight_layers = my_rgb_layers;
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(0, layer_state_cmp(state, _ALPHA1));

    rgblight_set_layer_state(3, layer_state_cmp(state, _NUM));
    rgblight_set_layer_state(4, layer_state_cmp(state, _NAV));
    rgblight_set_layer_state(2, layer_state_cmp(state, _SYM));
    return state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(1, layer_state_cmp(state, _ALPHA2));
    rgblight_set_layer_state(3, layer_state_cmp(state, _NUM));
    rgblight_set_layer_state(4, layer_state_cmp(state, _NAV));
    rgblight_set_layer_state(2, layer_state_cmp(state, _SYM));
    rgblight_set_layer_state(5, layer_state_cmp(state, _MACRO));
    return state;
}


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_ALPHA1] = LAYOUT_grid(
        KC_P,    KC_W,    KC_R,    KC_D,   KC_F,                            
        LT(_SYM, KC_A),    KC_T,    KC_H,    KC_E,    KC_O,                           
        LT(_NUM, KC_Y),    KC_S,    KC_N,    KC_I,    KC_U,                           
        KC_ENT, KC_DOT, LT(_MACRO, KC_COMMA),  LT(_NAV, KC_BSPC), LT(_ALPHA2, KC_SPC)
    ),

    [_ALPHA2] = LAYOUT_grid(
        KC_Q,    KC_M,    KC_B,    KC_J,  KC_DQUO  ,                           
        KC_V,    KC_C,    KC_L,    KC_Z,   KC_QUOT ,                           
        KC_X,    KC_G,    KC_K,   KC_SCLN , KC_COLON ,                            
        OSM(MOD_LCTL),   OSM(MOD_LALT),   OSM(MOD_LSFT),    OSM(MOD_LGUI),  KC_TRNS         
    ),


    [_NUM] = LAYOUT_grid(
        KC_1,    KC_2,    KC_3, KC_4,    KC_5,
        KC_6, KC_7,    KC_8,    KC_9, KC_0, 
        KC_TRNS , KC_UNDS, KC_MINUS, KC_PLUS, KC_EQUAL,                                                         
        DF(_ALPHA1),   DF(_NAV),    DF(_SYM), KC_COMMA,  KC_LSFT
    ),

    [_NAV] = LAYOUT_grid(
        KC_ESC,    KC_DEL,    KC_UP,    KC_BSPC,   SS_JON ,                              
        KC_TAB,    KC_LEFT,    KC_DOWN, KC_RIGHT,   SS_ARROW ,                             
        KC_LCTL,    KC_TILD,    KC_SLSH,    KC_GRV,  SS_DARROW ,                            
       KC_BSLS ,    KC_QUES,   KC_LSFT,    KC_TRNS,  KC_PIPE
    ),


    [_SYM] = LAYOUT_grid(
        KC_EXLM, KC_AT, KC_HASH, KC_DOLLAR, KC_PERCENT,
        KC_TRNS , KC_AMPR, KC_ASTR,  KC_LT,  KC_GT,  
       KC_CIRC,   KC_LCBR,  KC_RCBR, KC_LBRC,  KC_RBRC,     
        DF(_ALPHA1),    DF(_NUM),    DF(_NAV),    DF(_SYM), DF(_MACRO)  
    ),

    [_MACRO] = LAYOUT_grid(
        KC_VOLU,       KC_VOLD,    KC_MUTE,   KC_TRNS, KC_TRNS ,                  
        LGUI(KC_A),    LGUI(KC_S),    LGUI(KC_SPC), LGUI(KC_W), KC_LT,                    
        LGUI(KC_Z),    LGUI(KC_X),    LGUI(KC_C), LGUI(KC_V),  KC_GT ,                            
        DF(_ALPHA1),    DF(_NUM),    DF(_NAV),    DF(_SYM), DF(_MACRO)       
    )
};
