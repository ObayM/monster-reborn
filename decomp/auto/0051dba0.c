#include "../decomp.h"

/* looks up an indexed palette colour and blends it into the 16-bit pixel at param_2 */
GAME_FN(0x51dba0, THISCALL, uint32_t, Palette_BlendPixel_51dba0,
        (uint8_t *self, uint16_t *param_2, uint32_t *param_3)) {
    uint32_t value = *param_3;
    uint32_t base = ((uint32_t)*self << 8) & 0xffffu;

    uint32_t i1 = (value >> 7) & 0xf8u;
    uint32_t i2 = (value >> 2) & 0xf8u;
    uint32_t i3 = (value << 3) & 0xffu;

    uint32_t b1 = ((const uint8_t *)0xa2ee04)[base + i1] & 0xf8u;
    uint32_t b2 = ((const uint8_t *)0xa2ee04)[base + i2] & 0xf8u;
    uint32_t b3 = ((const uint8_t *)0xa2ee04)[base + i3] >> 3;

    uint32_t packed = ((((b1 << 5) | b2) << 2) | b3) & 0xffffu;
    uint32_t index = (((value >> 16) & 0xfu) << 16) + packed;

    uint32_t pal = ((const uint16_t *)0x82ee04)[index];
    uint32_t pixel = *param_2;

    uint32_t mask = ((pal ^ pixel) & 0x7bdeu) + (pal & pixel) * 2u;
    mask = ((mask >> 5) & 0x421u);
    mask = (mask + 0x3defu) ^ 0x3defu;

    uint32_t out = (pal - mask + pixel) | mask;
    *param_2 = (uint16_t)out;
    return out;
}
