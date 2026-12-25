/* Which keys and pad buttons do what (vtable GameKeys_Vtable), and the set used while typing (TextKeys_Vtable) */
#pragma once
#include "std.h"

typedef struct GameKeys {
    uint32_t vtbl;              /* 0x000 */
    uint8_t unknown_04[0x5c4];  /* 0x004  per action a list of (device, key) pairs, 16 bytes each from 0x4c */
    uint8_t disabled;           /* 0x5c8 */
    uint8_t unknown_5c9[0x42f]; /* 0x5c9  the keyboard at 0x5cc, the pad at 0x7e0 */
    uint32_t idle_frames;       /* 0x9f8  TextKeys keeps a pointer to itself here */
} GameKeys;
_Static_assert(sizeof(GameKeys) == 0x9fc, "Keys");
_Static_assert(offsetof(GameKeys, disabled) == 0x5c8, "Keys.disabled");

typedef struct TextKeys {
    GameKeys keys;                  /* 0x000 */
    uint32_t idle_frames;       /* 0x9fc  up to 0xff */
} TextKeys;
_Static_assert(sizeof(TextKeys) == 0xa00, "TextKeys");

/* actions that are known */
enum {
    KEY_UP = 1,
    KEY_DOWN = 2,
    KEY_LEFT = 3,
    KEY_RIGHT = 4,
    KEY_CONFIRM = 6,
    KEY_CANCEL = 0x14,
    KEY_SHIFT = 0x15,
};
