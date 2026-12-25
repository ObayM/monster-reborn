/* A rectangle drawn with dashes that run along its sides, around a selection (vtable DashRect_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "image_list.h"
#include "surface.h"

typedef struct DashRect {
    ScreenObject base;          /* 0x000 */
    uint32_t self;              /* 0x010 */
    Layout pictures;            /* 0x014  deck_c/line.txt: a dash across and one down */
    Surface surface;            /* 0x0a0 */
    uint8_t unknown_120[0x10];  /* 0x120 */
    int32_t phase;              /* 0x130 */
    int32_t left;               /* 0x134 */
    int32_t top;                /* 0x138 */
    int32_t right;              /* 0x13c */
    int32_t bottom;             /* 0x140 */
    uint32_t has_area;          /* 0x144  else only a line */
    uint8_t animated;           /* 0x148 */
} DashRect;
_Static_assert(sizeof(DashRect) == 0x14c, "DashRect");
_Static_assert(offsetof(DashRect, phase) == 0x130, "DashRect.phase");
_Static_assert(offsetof(DashRect, animated) == 0x148, "DashRect.animated");
