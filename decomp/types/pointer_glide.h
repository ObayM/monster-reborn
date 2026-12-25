/* Moves the real mouse pointer to a spot by itself, when the keyboard is in use (Pointer_Object) */
#pragma once
#include "std.h"

typedef struct PointerGlide {
    uint8_t unknown_00[0x40];   /* 0x00 */
    uint8_t moving;             /* 0x40 */
    uint8_t stop_if_moved;      /* 0x41 */
    int32_t dx;                 /* 0x44 */
    int32_t dy;                 /* 0x48 */
    int32_t from_x;             /* 0x4c */
    int32_t from_y;             /* 0x50 */
    int32_t time;               /* 0x54  a Range: it goes on from here */
    uint8_t unknown_58[4];      /* 0x58 */
    int32_t end_time;           /* 0x5c */
} PointerGlide;
_Static_assert(sizeof(PointerGlide) == 0x60, "PointerGlide");
_Static_assert(offsetof(PointerGlide, dx) == 0x44, "PointerGlide.dx");
