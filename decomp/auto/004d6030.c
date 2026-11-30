#include "../decomp.h"

/* blend a 16-bit pixel in *dst with *src using a lookup table selected by alpha (param & 0xf0) */
GAME_FN(0x4d6030, THISCALL, void, Pixel16_Blend_4d6030, (uint16_t *dst, uint16_t *src, uint32_t alpha)) {
    if (*dst != *src) {
        uint32_t a = (alpha & 0xf0) << 12;
        uint32_t d = *dst;
        uint32_t s = *src;
        uint16_t lo = GAME_VAR(uint16_t, 0x62ee04 + ((a ^ 0xf0000) + d) * 2);
        uint16_t hi = GAME_VAR(uint16_t, 0x62ee04 + (s + a) * 2);
        *dst = (uint16_t)(lo + hi);
    }
}
