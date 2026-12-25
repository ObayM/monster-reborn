#include "../decomp.h"

/* packs three source bytes into a 15-bit RGB555 value at dst */
GAME_FN(0x4c77f0, FASTCALL, uint32_t, Pixel555_From24, (uint16_t *dst, uint32_t unused_edx, uint8_t *src)) {
    uint8_t blue = src[0];
    uint8_t green = src[1];
    uint8_t red = src[2];
    uint32_t value = ((uint32_t)(red & 0xf8) << 5) | (uint32_t)(green & 0xf8);
    value = (value << 2) | (uint32_t)(blue >> 3);
    *dst = (uint16_t)value;
    (void)unused_edx;
    return (uint32_t)dst;
}
