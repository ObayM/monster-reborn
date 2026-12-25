#include "../decomp.h"

/* remaps a 24-bit color through two tables selected by *self, then blends it into *param2 */
GAME_FN(0x51dc70, THISCALL, uint32_t, Tinted24_Add, (uint32_t *self, uint32_t *param2, uint32_t *param3)) {
    const uint8_t *table1 = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *table2 = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t v = *param3;
    uint32_t base = (*self) << 8;

    uint32_t b0 = v & 0xff;
    uint32_t b1 = (v >> 8) & 0xff;
    uint32_t b2 = (v >> 16) & 0xff;

    uint32_t c2 = table2[table1[base + b2]];
    uint32_t c1 = table2[table1[base + b1]];
    uint32_t c0 = table2[table1[base + b0]];

    uint32_t a = c0 | (c1 << 8) | (c2 << 16);
    uint32_t b = (*param2) & 0xffffff;

    uint32_t mask = ((a ^ b) & 0xfefefe) + ((a & b) << 1);
    mask >>= 8;
    mask &= 0x010101;
    mask += 0x7f7f7f;
    mask ^= 0x7f7f7f;

    uint32_t out = ((a - mask) + b) | mask;

    *(uint16_t *)(void *)param2 = (uint16_t)out;
    *((uint8_t *)param2 + 2) = (uint8_t)(out >> 16);

    return out >> 16;
}
