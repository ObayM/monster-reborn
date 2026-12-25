/* Numbers written with a strip of digit pictures, with minus and plus after them if it has 12 */
#pragma once
#include "surface.h"

typedef struct NumberFont {
    uint32_t vtbl;              /* 0x00 */
    Surface *glyphs;            /* 0x04 */
    int32_t columns;            /* 0x08 */
} NumberFont;
_Static_assert(sizeof(NumberFont) == 0x0c, "NumberFont");
