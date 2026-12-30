// SPDX-License-Identifier: GPL-2.0-or-later
// Planck rev7, macOS "Norwegian" input source.
#include QMK_KEYBOARD_H

enum layers { _BASE, _NUM, _TYPO, _FN, _ADJUST };

// Norwegian keys, named by what macOS types
#define NO_ARNG KC_LBRC // å
#define NO_OSTR KC_SCLN // ø
#define NO_AE   KC_QUOT // æ
#define NO_MINS KC_SLSH // - _
#define NO_PLUS KC_MINS // + ?
#define NO_ACUT KC_EQL  // ´ `
#define NO_DIAE KC_RBRC // ¨ ^ ~
#define NO_AT   KC_NUHS // @ *
#define NO_APOS KC_GRV  // ' §  (swap with NO_LABK if macOS types < here)
#define NO_LABK KC_NUBS // < >

// Typography (Option combinations)
#define TY_LGIL S(A(KC_V))     // «
#define TY_RGIL S(A(KC_B))     // »
#define TY_LDQU S(A(KC_N))     // “
#define TY_RDQU S(A(KC_M))     // ”
#define TY_LSQU A(KC_N)        // ‘
#define TY_RSQU A(KC_M)        // ’
#define TY_NDSH A(NO_MINS)     // –
#define TY_ELIP A(KC_DOT)      // …
#define TY_LBRC A(KC_8)        // [
#define TY_RBRC A(KC_9)        // ]
#define TY_LCBR S(A(KC_8))     // {
#define TY_RCBR S(A(KC_9))     // }

// Home row mods: Control on A/Ø, Option on S/L, Command on D/K, Shift on F/J
#define HM_A LCTL_T(KC_A)
#define HM_S LALT_T(KC_S)
#define HM_D LGUI_T(KC_D)
#define HM_F LSFT_T(KC_F)
#define HM_J RSFT_T(KC_J)
#define HM_K RGUI_T(KC_K)
#define HM_L RALT_T(KC_L)
#define HM_OSTR RCTL_T(NO_OSTR)

// macOS screenshot of a selection to the clipboard: Control+Shift+Command+4
#define MAC_SHOT C(SGUI(KC_4))
#define MAC_PSTE G(KC_V) // Command+V
#define MAC_COPY G(KC_C) // Command+C

// Angle brackets on the Typo layer
#define TY_LABK NO_LABK     // <
#define TY_RABK S(NO_LABK)  // >

// TY_QUO: “ ” on their own, ‘ ’ with Shift. APP: step through open apps
enum custom_keycodes { TY_QUO_L = SAFE_RANGE, TY_QUO_R, APP_NEXT };

// How long Command stays down after the last app switcher step
#define APP_SWITCH_TIMEOUT 750

#define NUM     MO(_NUM)
#define TYP_SPC LT(_TYPO, KC_SPC)
#define FN      MO(_FN)

const uint16_t PROGMEM io_combo[]   = {KC_I, KC_O, COMBO_END};
const uint16_t PROGMEM kl_combo[]   = {HM_K, HM_L, COMBO_END};
const uint16_t PROGMEM sd_combo[]   = {HM_S, HM_D, COMBO_END};
const uint16_t PROGMEM we_combo[]   = {KC_W, KC_E, COMBO_END};
const uint16_t PROGMEM apos_combo[] = {KC_COMM, KC_DOT, COMBO_END};

combo_t key_combos[] = {
    COMBO(io_combo, KC_BSPC),
    COMBO(kl_combo, KC_ENT),
    COMBO(sd_combo, KC_TAB),
    COMBO(we_combo, KC_ESC),
    COMBO(apos_combo, TY_RSQU),
};

/* clang-format off */
// Hands for Chordal Hold. '*' exempts the bottom row, thumbs included.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT_planck_2x2u(
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
    '*', '*', '*', '*',   '*',      '*',   '*', '*', '*', '*'
);

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_BASE] = LAYOUT_planck_2x2u(
    MAC_SHOT, KC_Q,   KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    NO_ARNG,
    APP_NEXT, HM_A,   HM_S,    HM_D,    HM_F,    KC_G,    KC_H,    HM_J,    HM_K,    HM_L,    HM_OSTR, NO_AE,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  NO_MINS, KC_RSFT,
    MAC_PSTE, MAC_COPY, XXXXXXX, XXXXXXX,    NUM,              TYP_SPC,      FN,      XXXXXXX, XXXXXXX, XXXXXXX
),

[_NUM] = LAYOUT_planck_2x2u(
    _______, _______, _______, _______, _______, _______, _______, KC_7,    KC_8,    KC_9,    NO_PLUS, NO_ACUT,
    _______, _______, _______, _______, _______, _______, _______, KC_4,    KC_5,    KC_6,    NO_DIAE, NO_AT,
    _______, NO_APOS, NO_LABK, _______, _______, _______, _______, KC_1,    KC_2,    KC_3,    _______, _______,
    _______, _______, _______, _______,      _______,          KC_0,         _______, _______, _______, _______
),

[_TYPO] = LAYOUT_planck_2x2u(
    _______, TY_LGIL, TY_RGIL, TY_QUO_L, TY_QUO_R, _______, _______, _______, _______, _______, _______, _______,
    _______, TY_LABK, TY_RABK, TY_LBRC, TY_RBRC, _______, _______, _______, _______, _______, _______, _______,
    _______, TY_NDSH, TY_ELIP, TY_LCBR, TY_RCBR, _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______,      _______,          _______,      _______, _______, _______, _______
),

[_FN] = LAYOUT_planck_2x2u(
    _______, _______, KC_UP,   _______, _______, _______, _______, _______, _______, KC_VOLD, KC_VOLU, KC_DEL,
    _______, KC_LEFT, KC_DOWN, KC_RGHT, _______, _______, _______, _______, _______, _______, _______, _______,
    _______, UG_TOGG, UG_NEXT, UG_VALD, UG_VALU, _______, _______, KC_MUTE, _______, _______, _______, _______,
    _______, _______, _______, _______,      _______,          _______,      _______, _______, _______, _______
),

[_ADJUST] = LAYOUT_planck_2x2u(
    _______, QK_BOOT, EE_CLR,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    _______, AU_ON,   AU_OFF,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
    _______, _______, _______, _______,      _______,          _______,      _______, _______, _______, _______
),
};
/* clang-format on */

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _NUM, _TYPO, _ADJUST);
}

// Flow Tap: keys that count as "typing", including å ø æ
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false; // not during shortcuts
    }
    switch (get_tap_keycode(keycode)) {
        case KC_SPC:
        case KC_A ... KC_Z:
        case NO_ARNG:
        case NO_OSTR:
        case NO_AE:
        case KC_COMM:
        case KC_DOT:
        case NO_MINS:
            return true;
    }
    return false;
}

// Only the home row mods use Flow Tap; the thumb layer keys are exempt
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    switch (keycode) {
        case HM_F:
        case HM_J:
            // Right after Space, let Shift work at once for capitals
            if (get_tap_keycode(prev_keycode) == KC_SPC) {
                return 0;
            }
            // fall through
        case HM_A:
        case HM_S:
        case HM_D:
        case HM_K:
        case HM_L:
        case HM_OSTR:
            // Never on a thumb layer, so home row Shift works there at once
            if (get_highest_layer(layer_state) == _BASE && is_flow_tap_key(prev_keycode)) {
                return FLOW_TAP_TERM;
            }
    }
    return 0;
}

// Chords on home row mods fire only when tapped, so holding them gives the mods
bool get_combo_must_tap(uint16_t combo_index, combo_t *combo) {
    return combo->keycode == KC_TAB || combo->keycode == KC_ENT;
}

// App switcher: Command stays down between steps, so the keys can walk
// through all open apps. It lets go after a pause, or at the next other key
static bool     app_switching = false;
static uint8_t  app_keys_held = 0;
static uint16_t app_timer     = 0;

static void app_switch_end(void) {
    if (app_switching) {
        app_switching = false;
        unregister_code(KC_LGUI);
    }
}

void housekeeping_task_user(void) {
    if (app_switching && app_keys_held == 0 && timer_elapsed(app_timer) > APP_SWITCH_TIMEOUT) {
        app_switch_end();
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == APP_NEXT) { // with Shift held: previous app
        if (record->event.pressed) {
            if (!app_switching) {
                app_switching = true;
                register_code(KC_LGUI);
            }
            app_keys_held++;
            tap_code(KC_TAB);
        } else if (app_keys_held > 0) {
            app_keys_held--;
        }
        app_timer = timer_read();
        return false;
    }
    if (app_switching && record->event.pressed && keycode != KC_LSFT && keycode != KC_RSFT) {
        if (keycode == KC_ESC) { // cancel without switching
            tap_code(KC_ESC);
            app_switch_end();
            return false;
        }
        app_switch_end();
    }
    if (keycode != TY_QUO_L && keycode != TY_QUO_R) {
        return true;
    }
    if (record->event.pressed) {
        const bool    left = keycode == TY_QUO_L;
        const uint8_t mods = get_mods();
        if (mods & MOD_MASK_SHIFT) {
            del_mods(MOD_MASK_SHIFT); // ‘ is Option without Shift
            tap_code16(left ? TY_LSQU : TY_RSQU);
            set_mods(mods);
            send_keyboard_report();
        } else {
            tap_code16(left ? TY_LDQU : TY_RDQU);
        }
    }
    return false;
}

// Caps Word cues, using the Caps Lock sounds
#ifdef AUDIO_ENABLE
float caps_on_song[][2]  = SONG(CAPS_LOCK_ON_SOUND);
float caps_off_song[][2] = SONG(CAPS_LOCK_OFF_SOUND);
#endif

void caps_word_set_user(bool active) {
#ifdef AUDIO_ENABLE
    if (active) {
        PLAY_SONG(caps_on_song);
    } else {
        PLAY_SONG(caps_off_song);
    }
#endif
}

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Capitalised, including å ø æ; hyphen becomes underscore
        case KC_A ... KC_Z:
        case NO_ARNG:
        case NO_OSTR:
        case NO_AE:
        case NO_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        // Continue the word unshifted
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case S(NO_MINS):
            return true;
        default:
            return false;
    }
}
