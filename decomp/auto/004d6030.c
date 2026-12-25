#include "../decomp.h"

/* blends a 16-bit pixel toward another through a table picked by the alpha nibble */
GAME_FN(0x4d6030, THISCALL, void, Pixel565_Mix, (uint16_t *dst, uint16_t *src, uint32_t alpha)) {
    const uint16_t *table = (const uint16_t *)ADDR(Pixel_Scale565);

    if (*dst != *src) {
        uint32_t a = (alpha & 0xf0) << 12;
        uint32_t d = *dst;
        uint32_t s = *src;
        uint16_t lo = table[(a ^ 0xf0000) + d];
        uint16_t hi = table[s + a];
        *dst = (uint16_t)(lo + hi);
    }
}
