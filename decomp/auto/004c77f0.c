#include "../decomp.h"

/* Packs three source bytes into a 15-bit RGB555 value and writes it to dst */
GAME_FN(0x4c77f0, FASTCALL, uint32_t, RGB555_Pack_4c77f0, (uint16_t *dst, uint32_t unused_edx, uint8_t *src)) {
    uint8_t b0 = src[0];
    uint8_t b1 = src[1];
    uint8_t b2 = src[2];
    uint32_t value = ((uint32_t)(b2 & 0xf8) << 5) | (uint32_t)(b1 & 0xf8);
    value = (value << 2) | (uint32_t)(b0 >> 3);
    *dst = (uint16_t)value;
    (void)unused_edx;
    return (uint32_t)dst;
}
