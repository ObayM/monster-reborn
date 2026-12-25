/* The mouse: the buttons from window messages, then with position and click edges */
#pragma once
#include "std.h"

/* vtable Mouse_Vtable */
typedef struct Mouse {
    uint32_t vtbl;              /* 0x00 */
    uint8_t right;              /* 0x04 */
    uint8_t left;               /* 0x05 */
    uint8_t old_right;          /* 0x06 */
    uint8_t old_left;           /* 0x07 */
    uint8_t no_clip;            /* 0x08  keep the buttons when outside the window */
} Mouse;
_Static_assert(sizeof(Mouse) == 0x0c, "Mouse");

/* vtable MouseState_Vtable. GameMouse in game_mouse.h goes on from here */
typedef struct MouseState {
    Mouse mouse;                /* 0x00 */
    uint8_t right_now;          /* 0x0c  button 1 */
    uint8_t left_now;           /* 0x0d  button 2 */
    uint32_t buttons;           /* 0x10  bit 0 right, bit 1 left */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    uint32_t locked_for;        /* 0x1c  frames left without clicks */
} MouseState;
_Static_assert(sizeof(MouseState) == 0x20, "MouseState");
_Static_assert(offsetof(MouseState, right_now) == 0x0c, "MouseState.right_now");
_Static_assert(offsetof(MouseState, x) == 0x14, "MouseState.x");
