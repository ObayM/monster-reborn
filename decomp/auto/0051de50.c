#include "../decomp.h"

/* Maps src's 24-bit color through a palette selected by src's high byte and
   subtracts it, clamping per byte at zero, from the 24-bit color at dst.
   Does nothing when src's low 24 bits equal the this object's reference color. */
GAME_FN(0x51de50, THISCALL, uint32_t, Keyed24_SubFaded, (const uint32_t *self, uint8_t *dst, const uint8_t *src)) {
    uint32_t s = *(const uint32_t *)src;
    if (((s ^ self[0]) & 0xffffffu) == 0)
        return (uint32_t)(uintptr_t)src;

    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t base = (uint32_t)src[3] << 8;
    uint32_t T = (uint32_t)tbl[base + src[0]]
               | ((uint32_t)tbl[base + src[1]] << 8)
               | ((uint32_t)tbl[base + src[2]] << 16);

    uint32_t A = *(const uint32_t *)dst & 0xffffffu;
    uint32_t x = ~A;
    uint32_t edx = (x ^ T) & 0xfefefeu;
    uint32_t edi = x & T;
    uint32_t S = edx + edi * 2;
    uint32_t M = (S >> 8) & 0x10101u;
    M = (M + 0x7f7f7fu) ^ 0x7f7f7fu;
    uint32_t res = (A | M) - (T | M);

    *(uint16_t *)dst = (uint16_t)res;
    dst[2] = (uint8_t)(res >> 16);
    return res >> 16;
}
