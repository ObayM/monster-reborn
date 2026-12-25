/* Game pads: winmm joysticks, DirectInput pads and the switch between them */
#pragma once
#include "std.h"

/* this update's buttons and the last one's (vtable Buttons_Vtable, PadDevice_Vtable for a device) */
typedef struct Buttons {
    uint32_t vtbl;              /* 0x00 */
    uint32_t current;           /* 0x04  which half of down is this update */
    uint8_t down[2][0x100];     /* 0x08 */
} Buttons;
_Static_assert(sizeof(Buttons) == 0x208, "Buttons");

/* vtable Joystick_Vtable */
typedef struct Joystick {
    Buttons buttons;            /* 0x00 */
    uint8_t ready;              /* 0x208 */
    uint32_t joy_id;            /* 0x20c  0 or 1 */
    uint32_t button_count;      /* 0x210 */
    uint32_t left_below;        /* 0x214  axis thresholds */
    uint32_t right_above;       /* 0x218 */
    uint32_t up_below;          /* 0x21c */
    uint32_t down_above;        /* 0x220 */
    uint32_t device;            /* 0x224  0, 1, or 2 for whichever answers */
} Joystick;
_Static_assert(sizeof(Joystick) == 0x228, "Joystick");
_Static_assert(offsetof(Joystick, device) == 0x224, "Joystick.device");

/* vtable DirectPad_Vtable, window messages through DirectPad_MessageVtable */
typedef struct DirectPad {
    Buttons buttons;            /* 0x00 */
    uint32_t message_vtbl;      /* 0x208 */
    uint8_t ready;              /* 0x20c */
    uint32_t unknown_210;       /* 0x210 */
    uint32_t button_count;      /* 0x214 */
    int32_t left_below;         /* 0x218 */
    int32_t right_above;        /* 0x21c */
    int32_t up_below;           /* 0x220 */
    int32_t down_above;         /* 0x224 */
    uint32_t device;            /* 0x228  3 to 18 */
    uint32_t input;             /* 0x22c  IDirectInputDevice2 */
    uint8_t instance[0x244];    /* 0x230  DIDEVICEINSTANCE */
    uint8_t caps[0x2c];         /* 0x474  DIDEVCAPS */
    uint8_t has_state;          /* 0x4a0 */
} DirectPad;
_Static_assert(sizeof(DirectPad) == 0x4a4, "DirectPad");
_Static_assert(offsetof(DirectPad, input) == 0x22c, "DirectPad.input");
_Static_assert(offsetof(DirectPad, caps) == 0x474, "DirectPad.caps");

/* what the game holds: makes the device for whatever number is set (vtable Pad_Vtable) */
typedef struct Pad {
    Buttons buttons;            /* 0x00 */
    uint32_t button_count;      /* 0x208 */
    uint32_t device;            /* 0x20c  PAD_DEVICE_NONE for none */
    uint8_t owns;               /* 0x210 */
    Buttons *impl;              /* 0x214  a Joystick or DirectPad */
} Pad;
_Static_assert(sizeof(Pad) == 0x218, "Pad");

enum { PAD_DEVICE_DIRECTINPUT = 3, PAD_DEVICE_NONE = 0x13 };

enum {
    PAD_POLL = 0x00,
    PAD_CLEAR = 0x04,
    PAD_IS_DOWN = 0x08,
    PAD_IS_PRESSED = 0x0c,
    PAD_GET_BUTTONS = 0x10,
    PAD_SET_BUTTON_COUNT = 0x14,
    PAD_GET_BUTTON_COUNT = 0x18,
    PAD_SET_DEVICE = 0x1c,
    PAD_IS_READY = 0x20,       /* on a Joystick or DirectPad */
    PAD_DEVICE_DELETE = 0x24,
};
