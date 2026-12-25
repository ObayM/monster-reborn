#include "../decomp.h"

/* packs masked red, green and blue components into a 16-bit 565 color */
GAME_FN(0x4d3420, THISCALL, void, Pixel565_Set, (uint16_t *dst, uint8_t r, uint8_t g, uint8_t b)) {
    *dst = (uint16_t)((((r & 0xf8) << 5 | (g & 0xfc)) << 3) | (b >> 3));
}
