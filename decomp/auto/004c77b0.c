#include "../decomp.h"

/* packs 3 bytes (r,g,b order at src[0..2]) into a 16-bit 5-6-5 value stored at dst */
GAME_FN(0x4c77b0, THISCALL, void, Pixel565_From24, (uint16_t *dst, uint8_t *src)) {
    uint32_t a = (uint32_t)(src[2] & 0xf8);
    uint32_t b = (uint32_t)(src[1] & 0xfc);
    uint32_t c = (uint32_t)(src[0] >> 3);
    uint32_t v = (((a << 5) | b) << 3) | c;
    *dst = (uint16_t)v;
}
