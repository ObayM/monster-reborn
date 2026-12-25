#include "../decomp.h"

/* packs three masked 8-bit components into a 16-bit 555 color value */
GAME_FN(0x4d3bd0, THISCALL, void, Pixel555_Set, (uint16_t *self, uint8_t r, uint8_t g, uint8_t b)) {
    *self = (uint16_t)(((r & 0xf8) << 5 | (g & 0xf8)) << 2 | (b >> 3));
}
