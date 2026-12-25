#include "../decomp.h"

/* remaps an RGB565 pixel through a selected 256-byte gamma table and stores it as RGB555 */
GAME_FN(0x504340, THISCALL, void, Pixel555_FadeChannels, (uint16_t *p, uint32_t param_2)) {
    uint32_t base = (param_2 & 0xffu) << 8;
    uint32_t v = *p;
    uint32_t ri = (v & 0x7c00u) >> 7;
    uint32_t gi = (v & 0x03e0u) >> 2;
    uint32_t bi = ((v & 0xffu) << 3) & 0xffu;
    uint32_t r = *(const uint8_t *)(ADDR(Pixel_MulTable) + base + ri) & 0xf8u;
    uint32_t g = *(const uint8_t *)(ADDR(Pixel_MulTable) + base + gi) & 0xf8u;
    uint32_t b = *(const uint8_t *)(ADDR(Pixel_MulTable) + base + bi) >> 3;
    *p = (uint16_t)((((r << 5) | g) << 2) | b);
}
