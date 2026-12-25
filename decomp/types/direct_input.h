/* DirectInput, the keyboard read through it, and the DirectSound object */
#pragma once
#include "pad.h"

/* vtable DirectInput_Vtable, shared by everyone who reads the keyboard */
typedef struct DirectInput {
    uint32_t vtbl;              /* 0x00 */
    uint32_t version3;          /* 0x04  IDirectInput */
    uint32_t version5;          /* 0x08 */
    uint8_t com_ready;          /* 0x0c */
} DirectInput;
_Static_assert(sizeof(DirectInput) == 0x10, "DirectInput");

/* vtable DirectKeyboard_Vtable, window messages through DirectKeyboard_MessageVtable */
typedef struct DirectKeyboard {
    Buttons keys;               /* 0x00  one byte per DirectInput key code, top bit is down */
    uint32_t message_vtbl;      /* 0x208 */
    uint32_t device;            /* 0x20c  IDirectInputDevice */
    uint8_t acquired;           /* 0x210 */
} DirectKeyboard;
_Static_assert(sizeof(DirectKeyboard) == 0x214, "DirectKeyboard");
_Static_assert(offsetof(DirectKeyboard, device) == 0x20c, "DirectKeyboard.device");

/* vtable DirectSound_Vtable */
typedef struct DirectSound {
    uint32_t vtbl;              /* 0x00 */
    uint32_t com;               /* 0x04  IDirectSound */
    uint32_t primary;           /* 0x08  IDirectSoundBuffer */
    uint32_t format_flags;      /* 0x0c */
    uint32_t window;            /* 0x10 */
    uint8_t com_ready;          /* 0x14 */
} DirectSound;
_Static_assert(sizeof(DirectSound) == 0x18, "DirectSound");
