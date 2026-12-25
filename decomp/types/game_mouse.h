/* The mouse with its wheel and click edges (vtable GameMouse_Vtable) */
#pragma once
#include "std.h"

typedef struct GameMouse {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[2];      /* 0x04 */
    uint8_t was_down1;          /* 0x06 */
    uint8_t was_down2;          /* 0x07 */
    uint8_t flag_08;            /* 0x08 */
    uint8_t unknown_09[3];      /* 0x09 */
    uint8_t down1;              /* 0x0c */
    uint8_t down2;              /* 0x0d */
    uint32_t buttons;           /* 0x10  bit 0 and 1 */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    uint32_t locked_for;        /* 0x1c  frames left without clicks */
    uint8_t consumed;           /* 0x20  no more presses this frame */
    int32_t wheel;              /* 0x24 */
    int32_t last_wheel;         /* 0x28 */
    int32_t next_wheel;         /* 0x2c  added up by the window messages */
    uint32_t still_frames;      /* 0x30  since it last moved or changed buttons */
} GameMouse;
_Static_assert(sizeof(GameMouse) == 0x34, "GameMouse");
_Static_assert(offsetof(GameMouse, wheel) == 0x24, "GameMouse.wheel");

enum {
    MOUSE_IS_PRESSED1 = 0x28,
    MOUSE_IS_PRESSED2 = 0x2c,
    MOUSE_IS_RELEASED1 = 0x34,
    MOUSE_IS_RELEASED2 = 0x38,
};
