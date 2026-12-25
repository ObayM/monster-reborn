/* The windows that pop up over the duel to ask something, and the buttons on them */
#pragma once
#include "std.h"
#include "image_list.h"

/* the window every dialog and card list is built on (vtable Popup_Vtable) */
typedef struct Popup {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04  the first 0x10 bytes are the ones every screen object has */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c  0x700 */
    int32_t answer;             /* 0x10 */
    int32_t fade;               /* 0x14  0x100 down to 0 while opening, -1 down to -0x100 while closing */
    uint8_t dragging;           /* 0x18 */
    uint8_t done;               /* 0x19  answered, closes when the animations are over */
    int32_t x;                  /* 0x1c  the middle of the window */
    int32_t y;                  /* 0x20 */
    int32_t drag_x;             /* 0x24 */
    int32_t drag_y;             /* 0x28 */
    int32_t width;              /* 0x2c */
    int32_t height;             /* 0x30 */
} Popup;
_Static_assert(sizeof(Popup) == 0x34, "Popup");
_Static_assert(offsetof(Popup, answer) == 0x10, "Popup.answer");

enum {
    POPUP_DELETE = 0x00,
    POPUP_IS_ACTIVE = 0x04,
    POPUP_UPDATE = 0x08,
    POPUP_DRAW = 0x0c,
    POPUP_SET_SIZE = 0x10,
    POPUP_DRAG = 0x14,
    POPUP_HIT_TEST = 0x18,
    POPUP_IS_IDLE = 0x1c,       /* nothing on it is still animating */
    POPUP_HANDLE_INPUT = 0x20,
    POPUP_ON_OPENED = 0x24,
    POPUP_ON_CLOSING = 0x28,
    POPUP_ON_CLOSED = 0x2c,
};

/* a popup with a text (vtable Dialog_Vtable) */
typedef struct Dialog {
    Popup popup;                /* 0x00 */
    String text;                /* 0x34 */
    uint8_t unknown_44;         /* 0x44  asks for extra height */
    uint8_t text_style[0x14];   /* 0x48  a vtable and a SharedRef */
    Layout pictures;            /* 0x5c */
} Dialog;
_Static_assert(sizeof(Dialog) == 0xe8, "Dialog");
_Static_assert(offsetof(Dialog, pictures) == 0x5c, "Dialog.pictures");

/* what buttons and scroll bars start with (vtable Control_Vtable): a place relative to the window they sit on */
typedef struct Control {
    uint32_t vtbl;              /* 0x00 */
    SharedRef game;             /* 0x04  where the mouse comes from */
    int32_t origin_x;           /* 0x14  the window's position */
    int32_t x;                  /* 0x18 */
    int32_t origin_y;           /* 0x1c */
    int32_t y;                  /* 0x20 */
} Control;
_Static_assert(sizeof(Control) == 0x24, "Control");

enum {
    CONTROL_DELETE = 0x00,
    CONTROL_SET_ORIGIN = 0x04,
    CONTROL_SET_POSITION = 0x0c,
    CONTROL_GET_POSITION = 0x10,
    CONTROL_DRAW = 0x14,
    CONTROL_HIT_TEST = 0x2c,
    CONTROL_UPDATE = 0x30,
};

/* a button of a dialog (vtable DialogButton_Vtable) */
typedef struct DialogButton {
    Control control;            /* 0x00 */
    uint8_t unknown_24;         /* 0x24 */
    uint8_t held;               /* 0x25 */
    uint8_t pressed;            /* 0x26 */
    int32_t hover_time;         /* 0x28  up to 0xff while the pointer is on it */
    int32_t press_time;         /* 0x2c */
    uint32_t kind;              /* 0x30  which button: 0 OK, 1 and 2 the two of a question, 3 one of a row */
    uint32_t unknown_34;        /* 0x34  second argument of the constructor, the place in a row */
} DialogButton;
_Static_assert(sizeof(DialogButton) == 0x38, "DialogButton");
_Static_assert(offsetof(DialogButton, kind) == 0x30, "DialogButton.kind");
