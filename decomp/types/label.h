/* A small picture on screen that can show a number: counters and limit marks of the deck editor (vtable Label_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "surface.h"

typedef struct Label {
    ScreenObject base;          /* 0x00 */
    Surface surface;            /* 0x10 */
    uint8_t unknown_90[0x0c];   /* 0x90 */
    int32_t unknown_9c;         /* 0x9c  -1 */
    int32_t x;                  /* 0xa0 */
    int32_t y;                  /* 0xa4 */
    int32_t unknown_a8;         /* 0xa8  -1 */
    uint8_t unknown_ac;         /* 0xac */
    int32_t scale_x;            /* 0xb0  0x10000 is full size */
    int32_t scale_y;            /* 0xb4 */
    uint8_t unknown_b8[0x20];   /* 0xb8 */
} Label;
_Static_assert(sizeof(Label) == 0xd8, "Label");
_Static_assert(offsetof(Label, x) == 0xa0, "Label.x");

enum {
    LABEL_DELETE = 0x00,
    LABEL_UPDATE = 0x08,
    LABEL_DRAW = 0x0c,
};
