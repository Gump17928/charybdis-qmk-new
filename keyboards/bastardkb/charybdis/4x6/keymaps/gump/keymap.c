/**
 * Personal keymap for @Gump17928. Sofle-flavored port on top of BastardKB Charybdis.
 */
#include QMK_KEYBOARD_H
#include "bk_pointing_device.h" // module header (also used by BastardKB's own keymaps) for bkpd_mode_* functions
#include "scroll_accel.h"

#ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
#    include "timer.h"
#endif

enum charybdis_keymap_layers {
    LAYER_BASE = 0,
    LAYER_LOWER,
    LAYER_RAISE,
    LAYER_POINTER,
    LAYER_ADJUST,
    LAYER_GAMING,
    LAYER_POINTER_R,
};

/** \brief Automatically enable sniping-mode on the pointer layer. */
#define CHARYBDIS_AUTO_SNIPING_ON_LAYER LAYER_POINTER

#ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
static uint16_t auto_pointer_layer_timer = 0;

#    ifndef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS
#        define CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS 1000
#    endif
       
#    ifndef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD
#        define CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD 8
#    endif
#endif

#define LOWER MO(LAYER_LOWER)
#define RAISE MO(LAYER_RAISE)
// Hold F to enter the trackball/pointer layer; tap for a normal F.
#define PT_F  LT(LAYER_POINTER, KC_F)
// Hold ; for the right-hand pointer layer (one-handed mouse use); tap for a normal ;.
#define PT_SCLN LT(LAYER_POINTER_R, KC_SCLN)

// Hold to turn the ball into Ctrl+scroll (zoom in most apps): holds Ctrl and enables drag-scroll.
enum custom_keycodes {
    CTL_SCRL = SAFE_RANGE,
};

#ifndef POINTING_DEVICE_ENABLE
#    define DRGSCRL KC_NO
#    define DPI_MOD KC_NO
#    define S_D_MOD KC_NO
#    define SNIPING KC_NO
#endif

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // BASE: Sofle-style outer column (`, Esc, Tab, Shift), Ctrl moved to left inner-top thumb.
  [LAYER_BASE] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       KC_TILD,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,    KC_0, KC_MINS,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_ESC,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,       KC_Y,    KC_U,    KC_I,    KC_O,    KC_P, KC_BSPC,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_TAB,    KC_A,    KC_S,    KC_D,    PT_F,    KC_G,       KC_H,    KC_J,    KC_K,    KC_L, PT_SCLN, KC_QUOT,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      KC_LSFT,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,       KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH, KC_RSFT,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  KC_LGUI, LOWER, KC_SPC,     KC_ENT,   RAISE,
                                            KC_LALT,  KC_LCTL,      KC_BSPC
  //                            ╰───────────────────────────╯ ╰──────────────────
  ),

  // LOWER: F-keys + symbols (left) + numpad (right). Top-right key of the left half toggles GAMING.
  [LAYER_LOWER] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       KC_GRV,   KC_F1,   KC_F2,   KC_F3,   KC_F4, TG(LAYER_GAMING),   KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,    KC_0,  KC_F12,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______,  KC_EQL, KC_MINS, KC_PLUS, KC_LCBR, KC_RCBR,    KC_LBRC, KC_RBRC, KC_SCLN, KC_COLN, KC_BSLS, _______,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, _______,    _______, _______,
                                            _______, _______,   _______
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

  // RAISE: nav + arrows on right hand (Sofle muscle memory), undo/cut/copy/paste on left home row.
  [LAYER_RAISE] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______,  KC_INS, KC_PSCR,  KC_APP, XXXXXXX, XXXXXXX,    KC_PGUP, XXXXXXX,   KC_UP, XXXXXXX,   KC_P0, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX, KC_CAPS,    KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT,  KC_DEL, KC_BSPC,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______, C(KC_Z), C(KC_X), C(KC_C), C(KC_V), XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, _______,    _______, _______,
                                            _______, _______,   _______
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

  // POINTER: unchanged from vendor except the F-slot is transparent (the layer-tap key lives there).
  [LAYER_POINTER] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX,   PZOOM, PVOLUME,   PTABS, DPI_MOD, S_D_MOD,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______, XXXXXXX,    XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, _______, DRGSCRL, SNIPING,  CURSOR, PBRIGHT,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  MS_BTN2, MS_BTN1, MS_BTN3,    XXXXXXX, XXXXXXX,
                                          CTL_SCRL, MS_BTN2,    XXXXXXX
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

  // ADJUST: auto-activated when LOWER + RAISE are held together. RGB + system keys.
  [LAYER_ADJUST] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
      QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    KC_LBRC,   KC_P7,   KC_P8,   KC_P9, KC_RBRC,  EE_CLR,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, RM_HUED, RM_HUEU, RM_SATD, RM_SATU, RM_NEXT,    KC_PPLS,   KC_P4,   KC_P5,   KC_P6, KC_PMNS, KC_PEQL,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      RM_TOGG, RM_VALD, RM_VALU, RM_SPDD, RM_SPDU, RM_PREV,    KC_PAST,   KC_P1,   KC_P2,   KC_P3, KC_PSLS, KC_PDOT,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, _______,    _______, _______,
                                            _______, _______,     KC_P0  //                            ╰──────────────────────────╯ ╰─────────────────╯
  ),

  // GAMING: left = QWERTY shifted one column right (F->D, E->W). Right half: the thumb stays on the ball, so every mouse key is
  // on a finger: bottom row = LMB RMB MMB M4 M5, wheel on row 2, plus 6-0, DPI and T/G/B; the home row is left empty on purpose.
  // Left top-right key (the 5) must stay transparent so LOWER's TG key can switch GAMING off.
  [LAYER_GAMING] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
      KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5,      KC_6,    KC_7,    KC_8,    KC_9,    KC_0, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    XXXXXXX, XXXXXXX, MS_WHLU, MS_WHLD, DPI_MOD,    XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      KC_LSFT,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    MS_WHLU, KC_N, KC_M, XXXXXXX, XXXXXXX,    XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    MS_WHLD, MS_BTN1, MS_BTN2, MS_BTN3, MS_BTN4,    MS_BTN5,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  XXXXXXX,   LOWER, KC_SPC,    XXXXXXX, XXXXXXX,
                                           KC_LALT, KC_LCTL,   XXXXXXX  //                            ╰──────────────────────────╯ ╰────────────────────╯
  ),

  // POINTER_R: hold ; for one-handed mouse use. Left half is transparent (typing and Shift still work) except the
  // left thumb buttons. Right home row J K L = buttons 1-3 (; stays transparent: it is the layer-tap key).
  [LAYER_POINTER_R] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
      _______, _______, _______, _______, _______, _______,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______, _______, _______, _______, _______, _______,    DPI_MOD, PBRIGHT, MS_BTN4, MS_BTN5, S_D_MOD, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______, _______, _______, _______, _______, _______,    XXXXXXX, MS_BTN1, MS_BTN2, MS_BTN3, _______, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      _______, _______, _______, _______, _______, _______,    SNIPING, DRGSCRL,  CURSOR,   PZOOM, PVOLUME,   PTABS,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  MS_BTN2, MS_BTN1, MS_BTN3,   CTL_SCRL, XXXXXXX,
                                          CTL_SCRL, MS_BTN2,    XXXXXXX
  //                            ╰──────────────────────────╯ ╰─────────────╯
  ),
};
// clang-format on

static bool ctl_scrl_held = false;

// Tri-layer: holding LOWER + RAISE together activates ADJUST.
// Also drops Ctrl if the pointer layers end while CTL_SCRL is held, so Ctrl cannot stick.
layer_state_t layer_state_set_user(layer_state_t state) {
    if (ctl_scrl_held && !layer_state_cmp(state, LAYER_POINTER) && !layer_state_cmp(state, LAYER_POINTER_R)) {
        unregister_code(KC_LCTL);
        ctl_scrl_held = false;
    }
    return update_tri_layer_state(state, LAYER_LOWER, LAYER_RAISE, LAYER_ADJUST);
}

// The pointing module also calls process_record_user, so this can run twice per event; keep it idempotent.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode != CTL_SCRL) {
        return true;
    }
    if (record->event.pressed) {
        if (!ctl_scrl_held) {
            ctl_scrl_held = true;
            register_code(KC_LCTL);
            bkpd_mode_set_active(MODE_DRAGSCROLL);
        }
    } else if (ctl_scrl_held) {
        bkpd_mode_release(MODE_DRAGSCROLL);
        unregister_code(KC_LCTL);
        ctl_scrl_held = false;
    }
    return false;
}

static scroll_accel_t scroll_accel_v, scroll_accel_h;

// Drag-scroll gets faster the faster the ball rolls (see scroll_accel.h). Ctrl+scroll (CTL_SCRL) stays 1:1 so zoom
// steps stay predictable. The pointing module also calls this hook, which scroll_accel_apply tolerates.
report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if (bkpd_mode_get_active_id() == MODE_DRAGSCROLL && !ctl_scrl_held) {
        const uint32_t now = timer_read32();
        mouse_report.v     = scroll_accel_apply(&scroll_accel_v, mouse_report.v, now);
        mouse_report.h     = scroll_accel_apply(&scroll_accel_h, mouse_report.h, now);
    }
    return mouse_report;
}

// Tapping another key while PT_F or PT_SCLN is held selects the pointer layer; rolls into the letter still type it.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode == PT_F || keycode == PT_SCLN;
}