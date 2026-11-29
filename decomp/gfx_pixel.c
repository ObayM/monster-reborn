/* Per-pixel helpers used by the software renderer. Pixels are 32-bit B,G,R,x. */
#include "decomp.h"

/* 256-entry remap tables, one per brightness level */
#define g_levelTables ((const uint8_t (*)[256])0xa2ee04)

/* Remaps B, G and R of one pixel through a brightness table and clears the spare byte. */
GAME_FN(0x4f8cc0, THISCALL, void, Pixel_ApplyLevel, (uint8_t *px, int level)) {
    const uint8_t *t = g_levelTables[level];
    px[2] = t[px[2]];
    px[1] = t[px[1]];
    uint8_t b = t[px[0]];
    px[3] = 0;
    px[0] = b;
}

/* dst += src per colour channel, clamping each channel at 255 (additive blending). */
GAME_FN(0x4f8d00, THISCALL, void, Pixel_AddSaturate, (uint32_t *dst, const uint32_t *src)) {
    uint32_t s = *src, d = *dst;
    /* bit 0 of each channel's next byte = that channel overflowed */
    uint32_t carry = ((((s ^ d) & 0xfefefe) + (s & d) * 2) >> 8) & 0x10101;
    uint32_t full = (carry + 0x7f7f7f) ^ 0x7f7f7f;   /* 0xff in every overflowed channel */
    *dst = (s - full + d) | full;
}

/* 16-bit pixels: 16 brightness levels per 64K colours, one remap table each */
#define g_levelTables16 ((const uint16_t *)0x62ee04)

/* Cross-fades two 16-bit pixels: dst = T[15 - a](dst) + T[a](src), with the level a in src[1]. */
GAME_FN(0x4cbde0, THISCALL, void, Pixel16_Blend, (uint16_t *dst, const uint16_t *src)) {
    uint32_t level = (uint32_t)(uint8_t)src[1] << 16;
    *dst = g_levelTables16[(level ^ 0xf0000) + *dst] + g_levelTables16[level + *src];
}

/* Remaps a 16-bit pixel through the table for brightness level (level >> 4). */
GAME_FN(0x4f6900, THISCALL, void, Pixel16_ApplyLevel, (uint16_t *px, uint32_t level)) {
    *px = g_levelTables16[(level & 0xf0) * 0x1000 + *px];
}
