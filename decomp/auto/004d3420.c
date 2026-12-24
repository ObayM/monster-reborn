#include "../decomp.h"

/* packs masked red/green/blue components into a 16-bit color stored through ECX */
GAME_FN(0x4d3420, THISCALL, void, PackRGB565_4d3420, (uint16_t *dst, uint8_t r, uint8_t g, uint8_t b)) {
    *dst = (uint16_t)(((((uint32_t)(r & 0xf8) << 5) | (uint32_t)(g & 0xfc)) << 3) | (uint32_t)(b >> 3));
}
