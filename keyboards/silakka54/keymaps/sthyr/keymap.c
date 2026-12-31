// Keymap Silakka54 de Sthyr, traducido desde Vial (vial.vil).
// Distribución del sistema: inglés internacional con AltGr, us(altgr-intl).
// Los símbolos ASCII son los de un teclado US (KC_*), sin teclas muertas;
// los caracteres del español salen con AltGr (alias AI_* más abajo).
// Tecla Compose del sistema en Bloq Despl (opción de XKB compose:sclk),
// usada por la macro de la raya.
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers {
    _BASE, _NAV, _NUM, _SYM, _FUN, _MOUSE, _GAME
};

// Home row mods
#define HM_A    LGUI_T(KC_A)     // A al tocar, Super al mantener
#define HM_R   LALT_T(KC_R)     // R al tocar, Alt al mantener
#define HM_S    LSFT_T(KC_S)     // S al tocar, Shift al mantener
#define HM_G    MEH_T(KC_G)      // G al tocar, Meh (Ctrl+Shift+Alt) al mantener
#define HM_N    RCTL_T(KC_N)     // N al tocar, Ctrl al mantener
#define HM_E    RSFT_T(KC_E)     // E al tocar, Shift al mantener
#define HM_I    LALT_T(KC_I)     // I al tocar, Alt al mantener
#define HM_O    RGUI_T(KC_O)     // O al tocar, Super al mantener

// Pulgares: tecla al tocar, capa (o Ctrl) al mantener
#define SPC_NAV LT(_NAV, KC_SPC)
#define TAB_CTL LCTL_T(KC_TAB)   // Tab al tocar, Ctrl al mantener
#define ENT_SYM LT(_SYM, KC_ENT)
#define BSP_NUM LT(_NUM, KC_BSPC)  // Borrar al tocar, Números al mantener
#define ESC_MOU LT(_MOUSE, KC_ESC) // Esc al tocar, Mouse al mantener

// Español con us(altgr-intl): AltGr + tecla
#define AI_NTIL RALT(KC_N)       // ñ (Ñ con Shift)
#define AI_ACUT RALT(KC_QUOT)    // ´ tecla muerta: ´ + vocal = vocal con tilde
#define AI_IQUE RALT(KC_SLSH)    // ¿
#define AI_IEXL RALT(S(KC_1))    // ¡
#define AI_LAQU RALT(KC_LBRC)    // «
#define AI_RAQU RALT(KC_RBRC)    // »

// Atajos de Emacs en la capa Navegación
#define E_MARCA C(KC_SPC)        // C-SPC: poner marca (Ctrl y Espacio comparten pulgar)
#define E_DESH  C(KC_SLSH)       // C-/: deshacer (undo)
#define E_REH   C(A(KC_UNDS))    // C-M-_: rehacer (undo-redo)
#define E_TABS  C(KC_TAB)        // C-TAB: pestaña siguiente (Ctrl está en la tecla Tab)
#define E_TABA  C(S(KC_TAB))     // C-S-TAB: pestaña anterior
#define E_MX    A(KC_X)          // M-x: ejecutar comando
#define E_CG    C(KC_G)          // C-g: cancelar
#define E_CX    C(KC_X)          // C-x: prefijo

// Portapapeles estilo CUA: funcionan igual en Emacs (vienen asignadas por
// defecto a kill-ring-save, yank y kill-region) y en las apps de KDE/GTK.
#define CB_COPY C(KC_INS)        // Copiar
#define CB_PSTE S(KC_INS)        // Pegar
#define CB_CUT  S(KC_DEL)        // Cortar
#define D_INI   C(KC_HOME)       // Inicio del documento/buffer
#define D_FIN   C(KC_END)        // Fin del documento/buffer

enum custom_keycodes {
    M_ACUTE = SAFE_RANGE, // Tilde suelta (´): tecla muerta dos veces
    M_RAYA,               // Raya (—): Compose + - - -
    M_NEQ,                // !=
    M_EQEQ,               // ==
    M_LTEQ,               // <=
    M_GTEQ,               // >=
    M_ARROW,              // ->
    M_FATAR,              // =>
    M_DCOLN,              // ::
    M_UPDIR,              // ../
    M_SAVE,               // C-x C-s: guardar
    M_BUF,                // C-x b: cambiar de buffer
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Base: Colemak-DH con home row mods
    [_BASE] = LAYOUT(
        TG(_GAME), XXXXXXX,   AI_IEXL,   KC_EXLM,   AI_IQUE,   KC_QUES,       XXXXXXX,   AI_LAQU,   AI_RAQU,   KC_APP,    XXXXXXX,   KC_PSCR,
        KC_ESC,    KC_Q,      KC_W,      KC_F,      KC_P,      KC_B,          KC_J,      KC_L,      KC_U,      KC_Y,      AI_ACUT,   KC_DEL,
        XXXXXXX,   HM_A,      HM_R,      HM_S,      KC_T,      HM_G,          KC_M,      HM_N,      HM_E,      HM_I,      HM_O,      KC_QUOT,
        CW_TOGG,   KC_Z,      KC_X,      KC_C,      KC_D,      KC_V,          KC_K,      KC_H,      KC_COMM,   KC_DOT,    AI_NTIL,   KC_MINS,
                                         ESC_MOU,   SPC_NAV,   TAB_CTL,       ENT_SYM,   BSP_NUM,   QK_REP
    ),
    // Navegación (mantener Espacio): flechas a la derecha; a la izquierda
    // atajos de Emacs arriba, modificadores en la fila base (para seleccionar
    // con Shift+flechas o C-flechas) y portapapeles abajo, en Z X C D V.
    [_NAV] = LAYOUT(
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
        _______, M_SAVE,  E_MX,    E_CG,    M_BUF,   E_CX,        _______, KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
        _______, KC_LGUI, KC_LALT, KC_LSFT, KC_LCTL, E_MARCA,     _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______,
        _______, E_DESH,  CB_CUT,  CB_COPY, CB_PSTE, E_REH,       _______, E_TABA,  D_INI,   D_FIN,   E_TABS,  _______,
                                   _______, _______, _______,     _______, _______, _______
    ),
    // Números (mantener Borrar con el pulgar derecho): numpad en la mano izquierda
    [_NUM] = LAYOUT(
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
        _______, KC_COLN, KC_7,    KC_8,    KC_9,    KC_PEQL,     _______, _______, _______, _______, _______, _______,
        _______, KC_PAST, KC_4,    KC_5,    KC_6,    KC_PPLS,     _______, _______, _______, _______, _______, _______,
        _______, KC_PSLS, KC_1,    KC_2,    KC_3,    KC_PMNS,     _______, _______, _______, _______, _______, _______,
                                   KC_COMM, KC_0,    KC_DOT,      _______, _______, _______
    ),
    // Símbolos (mantener Enter con el pulgar derecho).
    // Ergonomía (Silakka54, columnas escalonadas): lo más usado en la fila
    // base de anular/medio/índice; luego fila superior de medio/anular,
    // fila inferior del índice y meñique en la fila base; lo raro en la
    // columna interior, la fila inferior del anular/meñique y las esquinas.
    // La mano izquierda (la contraria al pulgar que activa la capa) lleva
    // los operadores: ! * / arriba, + = abajo, - y _ en los pulgares.
    // Rolls hacia adentro: += != (meñique -> anular), /* */.
    // Parejas en espejo, mismo dedo: () {} [] <>.
    // Mano derecha: comillas juntas en el rincón anular/meñique
    // (` arriba, " ' en la fila base, ´ abajo) y LaTeX/shell: \ $ # & |.
    // Fila superior: macros de digrafos. Pulgar izquierdo externo: Repetir.
    [_SYM] = LAYOUT(
        _______, _______, M_NEQ,   M_EQEQ,  M_LTEQ,  M_GTEQ,      M_ARROW, M_FATAR, M_DCOLN, M_UPDIR, _______, _______,
        _______, KC_EXLM, KC_ASTR, KC_SLSH, KC_COLN, KC_CIRC,     KC_TILD, KC_HASH, KC_DLR,  KC_BSLS, KC_GRV,  _______,
        _______, KC_PLUS, KC_EQL,  KC_LPRN, KC_LCBR, KC_SCLN,     KC_AMPR, KC_RCBR, KC_RPRN, KC_DQUO, KC_QUOT, KC_RALT,
        _______, KC_QUES, KC_PIPE, KC_LABK, KC_LBRC, KC_PERC,     KC_AT,   KC_RBRC, KC_RABK, M_RAYA,  M_ACUTE, _______,
                                   QK_REP,  KC_MINS, KC_UNDS,     _______, _______, _______
    ),
    // Función (mantener Espacio y Enter a la vez): F1-F12 como el numpad de
    // la capa Números; sistema a la derecha, lejos de los dedos.
    [_FUN] = LAYOUT(
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, QK_BOOT,
        _______, _______, KC_F7,   KC_F8,   KC_F9,   KC_F10,      _______, _______, _______, _______, _______, QK_RBT,
        _______, _______, KC_F4,   KC_F5,   KC_F6,   KC_F11,      _______, _______, _______, _______, _______, KC_NUM,
        _______, _______, KC_F1,   KC_F2,   KC_F3,   KC_F12,      _______, _______, _______, _______, _______, _______,
                                   _______, _______, _______,     _______, _______, _______
    ),
    // Mouse y multimedia (mantener Esc con el pulgar izquierdo, o combo H + , para fijarla)
    [_MOUSE] = LAYOUT(
        _______,   _______,   _______,   _______,   _______,   _______,       _______,   _______,   _______,   _______,   _______,   _______,
        _______,   _______,   _______,   _______,   KC_MPLY,   KC_VOLU,       MS_BTN5,   MS_WHLL,   MS_WHLD,   MS_WHLU,   MS_WHLR,   _______,
        _______,   _______,   KC_MUTE,   KC_MSTP,   _______,   KC_VOLD,       MS_BTN4,   MS_LEFT,   MS_DOWN,   MS_UP,     MS_RGHT,   _______,
        _______,   _______,   _______,   MS_ACL0,   MS_ACL1,   MS_ACL2,       _______,   _______,   _______,   _______,   _______,   _______,
                                         _______,   _______,   _______,       MS_BTN1,   MS_BTN2,   MS_BTN3
    ),
    // Juegos (TG desde la base)
    [_GAME] = LAYOUT(
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
        _______, KC_1,    KC_2,    KC_0,    KC_RGHT, _______,     _______, _______, _______, _______, _______, _______,
        _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_LSFT,     _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
                                   _______, KC_SPC,  KC_TAB,      _______, _______, _______
    )
};

// Chordal Hold: mano de cada tecla. '*' = exenta: los pulgares (Ctrl y capas)
// se pueden combinar con teclas de la misma mano (C-x, Espacio+F1, Enter+$...).
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    'L', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', 'R',
                   '*', '*', '*',     '*', '*', '*'
);

// Combos: dos teclas a la vez producen otra (para no usar el meñique)
const uint16_t PROGMEM combo_esc[]  = {KC_W, KC_F, COMBO_END};
const uint16_t PROGMEM combo_acut[]  = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM combo_acuti[] = {KC_C, KC_D, COMBO_END};
const uint16_t PROGMEM combo_mouse[] = {KC_H, KC_COMM, COMBO_END};
combo_t key_combos[] = {
    COMBO(combo_esc,   KC_ESC),     // W + F -> Esc
    COMBO(combo_acut,  AI_ACUT),    // , + . -> ´ (tecla muerta)
    COMBO(combo_acuti, AI_ACUT),    // C + D -> ´ con la izquierda: la vocal (ó, í, é, ú) queda en la otra mano
    COMBO(combo_mouse, TG(_MOUSE)), // H + , -> activar/desactivar Mouse
};

// Caps Word: qué teclas siguen en mayúsculas. Se reemplaza la versión de QMK
// para incluir la ñ (AltGr+n, con Shift = Ñ) y la tilde muerta (CAMIÓN).
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Con Shift: letras, Ñ y - (que pasa a _)
        case KC_A ... KC_Z:
        case AI_NTIL:
        case KC_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        // Sin Shift: números, borrar, _ y la tilde (para escribir CAMIÓN)
        case KC_1 ... KC_0:
        case KC_P1 ... KC_P0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
        case AI_ACUT:
            return true;
        // Cualquier otra tecla (espacio, puntuación...) apaga Caps Word
        default:
            return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }
    switch (keycode) {
        case M_ACUTE:
            // ´ + espacio da ' (regla de las tablas Compose de Linux);
            // la tecla muerta dos veces sí da ´ suelta.
            tap_code16(AI_ACUT);
            tap_code16(AI_ACUT);
            return false;
        case M_NEQ:   SEND_STRING("!="); return false;
        case M_EQEQ:  SEND_STRING("=="); return false;
        case M_LTEQ:  SEND_STRING("<="); return false;
        case M_GTEQ:  SEND_STRING(">="); return false;
        case M_ARROW: SEND_STRING("->"); return false;
        case M_FATAR: SEND_STRING("=>"); return false;
        case M_DCOLN: SEND_STRING("::"); return false;
        case M_UPDIR: SEND_STRING("../"); return false;
        case M_SAVE:  SEND_STRING(SS_LCTL("xs")); return false;
        case M_BUF:   SEND_STRING(SS_LCTL("x") "b"); return false;
        case M_RAYA:
            // Compose (Bloq Despl con compose:sclk) + - - - = —
            tap_code(KC_SCRL);
            tap_code(KC_MINS);
            tap_code(KC_MINS);
            tap_code(KC_MINS);
            return false;
    }
    return true;
}

// Tri-capa: Navegación + Símbolos a la vez = Función
layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _NAV, _SYM, _FUN);
}
