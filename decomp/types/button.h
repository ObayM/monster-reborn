/* A button made of pictures, clicked with the mouse or a key (vtable Button_Vtable) */
#pragma once
#include "std.h"
#include "image_list.h"

typedef struct Button {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    Layout pictures;            /* 0x10 */
    SharedRef input;            /* 0x9c  the mouse */
    int32_t x;                  /* 0xac */
    int32_t offset_x;           /* 0xb0 */
    int32_t y;                  /* 0xb4 */
    int32_t offset_y;           /* 0xb8 */
    uint8_t pointed_at;         /* 0xbc */
    uint8_t down;               /* 0xbd */
    uint8_t clicking;           /* 0xbe */
    uint8_t released;           /* 0xbf */
    uint8_t by_left;            /* 0xc0  which mouse buttons work it */
    uint8_t by_right;           /* 0xc1 */
    uint8_t is_default;         /* 0xc2 */
    uint8_t enabled;            /* 0xc3 */
    uint8_t clicked;            /* 0xc4 */
    uint8_t draw_mode;          /* 0xc5 */
} Button;
_Static_assert(sizeof(Button) == 0xc8, "Button");
_Static_assert(offsetof(Button, x) == 0xac, "Button.x");

enum {
    BUTTON_DELETE = 0x00,
    BUTTON_UPDATE = 0x08,
    BUTTON_DRAW = 0x0c,
    BUTTON_SET_POS = 0x10,
    BUTTON_GET_POS = 0x14,
    BUTTON_SET_OFFSET = 0x18,
    BUTTON_GET_OFFSET = 0x1c,
    BUTTON_SET_INPUT = 0x20,
    BUTTON_GET_INPUT = 0x24,
};
