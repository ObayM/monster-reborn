#include "../decomp.h"

/* palette-keyed pixel blend using a byte lookup table and a word lookup table */
GAME_FN(0x51e570, THISCALL, uint32_t, Palette_BlendPixel_51e570,
        (uint8_t *self, uint16_t *dst, uint32_t *key)) {
    if (*(uint16_t *)key == *(uint16_t *)(self + 4))
        return (uint32_t)(uintptr_t)key;

    uint32_t v = *key;
    uint32_t base = (uint32_t)self[0] << 8;

    uint32_t d7 = ((const uint8_t *)0xa2ee04)[base + ((v >> 7) & 0xf8)] & 0xf8;
    uint32_t d2 = ((const uint8_t *)0xa2ee04)[base + ((v >> 2) & 0xf8)] & 0xf8;
    uint32_t e = ((d7 << 5) | d2) << 2;
    uint32_t b3 = ((const uint8_t *)0xa2ee04)[base + ((v << 3) & 0xff)];
    e |= b3 >> 3;

    uint32_t nib = (v >> 16) & 0xf;
    uint32_t tidx = (nib << 16) | e;
    uint32_t A = *dst;
    uint32_t ecx = (nib << 16) | (uint32_t)((const uint16_t *)0x82ee04)[tidx];

    uint32_t notA = ~A;
    uint32_t edi = notA & ecx;
    uint32_t x = ((notA ^ ecx) & 0x7bde) + edi * 2;
    x >>= 5;
    x &= 0x421;
    x += 0x3def;
    x ^= 0x3def;

    uint32_t out = (x | A) - (x | ecx);
    *dst = (uint16_t)out;
    return out;
}
