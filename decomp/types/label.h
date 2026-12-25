/* A small picture on screen that can show a number: counters and limit marks of the deck editor (vtable Label_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "surface.h"

typedef struct Label {
    ScreenObject base;          /* 0x00 */
    Surface surface;            /* 0x10 */
    int32_t cell_width;         /* 0x90  of one cell of the picture, a strip of digits mostly */
    int32_t cell_height;        /* 0x94 */
    uint32_t picture;           /* 0x98  in Label_Pictures */
    int32_t shown_picture;      /* 0x9c  -1 */
    int32_t x;                  /* 0xa0 */
    int32_t y;                  /* 0xa4 */
    int32_t shown;              /* 0xa8  the cell or number, -1 */
    uint8_t unknown_ac;         /* 0xac */
    int32_t scale_x;            /* 0xb0  0x10000 is full size */
    int32_t scale_y;            /* 0xb4 */
    int32_t offset_x;           /* 0xb8  when it's centered */
    int32_t offset_y;           /* 0xbc */
    uint8_t draws_cell;         /* 0xc0  straight from the strip, not its own surface */
    uint8_t held;               /* 0xc1  pressed and not let go yet */
    uint8_t released;           /* 0xc2 */
    uint8_t clicked;            /* 0xc3 */
    uint8_t unknown_c4;         /* 0xc4  1 */
    uint32_t held_step;         /* 0xc8  so many cells further while it's held */
    uint8_t pointed;            /* 0xcc */
    uint8_t takes_left;         /* 0xcd  the mouse buttons that count */
    uint8_t takes_right;        /* 0xce */
    void *mouse;                /* 0xd0 */
    uint8_t centered;           /* 0xd4 */
    uint8_t enabled;            /* 0xd5 */
    uint8_t opaque;             /* 0xd6  drawn without a key color */
} Label;
_Static_assert(sizeof(Label) == 0xd8, "Label");
_Static_assert(offsetof(Label, x) == 0xa0, "Label.x");
_Static_assert(offsetof(Label, mouse) == 0xd0, "Label.mouse");

enum {
    LABEL_DELETE = 0x00,
    LABEL_UPDATE = 0x08,
    LABEL_DRAW = 0x0c,
};
