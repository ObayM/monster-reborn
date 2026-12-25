/* A line or block of GDI text and how to draw it */
#pragma once
#include "std.h"

typedef struct Font {
    uint32_t unknown_00;        /* 0x00 */
    String text;                /* 0x04 */
    uint32_t quality;           /* 0x14  CreateFont quality */
    uint32_t color2;            /* 0x18  second pass, 0xffffffff for none */
    uint32_t color1;            /* 0x1c  first pass, 0xffffffff for none */
    uint32_t back_color;        /* 0x20 */
    int32_t height;             /* 0x24 */
    String face;                /* 0x28 */
    int32_t line_height;        /* 0x38 */
    int32_t weight;             /* 0x3c */
    uint8_t italic;             /* 0x40 */
    uint8_t underline;          /* 0x41 */
    uint8_t strikeout;          /* 0x42 */
    int32_t offset_x;           /* 0x44 */
    int32_t offset_y;           /* 0x48 */
} Font;
_Static_assert(sizeof(Font) == 0x4c, "Font");
_Static_assert(offsetof(Font, face) == 0x28, "Font.face");
_Static_assert(offsetof(Font, offset_x) == 0x44, "Font.offset_x");
