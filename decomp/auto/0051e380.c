#include "../decomp.h"

/* transforms a 24-bit source colour through the object's palette tables and blends it into *dst */
GAME_FN(0x51e380, THISCALL, uint32_t, Tinted24_AddKeyed, (uint8_t *self, uint32_t *dst, uint32_t *src)) {
    uint32_t s = *src;
    if (((FIELD(uint32_t, self, 4) ^ s) & 0x00ffffffu) == 0) {
        return s;
    }

    uint32_t base = FIELD(uint32_t, self, 0) << 8;
    const uint8_t *tbl1 = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *tbl2 = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint8_t a0 = tbl1[base + (uint8_t)s];
    uint8_t a1 = tbl1[base + (uint8_t)(s >> 8)];
    uint8_t a2 = tbl1[base + (uint8_t)(s >> 16)];

    uint32_t x = (uint32_t)tbl2[a0]
               | ((uint32_t)tbl2[a1] << 8)
               | ((uint32_t)tbl2[a2] << 16);

    uint32_t d = *dst & 0x00ffffffu;
    uint32_t v = ((x ^ d) & 0x00fefefeu) + ((x & d) * 2u);
    v = (v >> 8) & 0x00010101u;
    v = (v + 0x007f7f7fu) ^ 0x007f7f7fu;

    uint32_t r = ((x - v) + d) | v;
    FIELD(uint16_t, dst, 0) = (uint16_t)r;
    FIELD(uint8_t, dst, 2) = (uint8_t)(r >> 16);
    return r >> 16;
}
