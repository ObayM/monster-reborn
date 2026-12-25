#include "../pixels.h"

/* blends one palette/color-table lookup into a 16-bit accumulator using a 16-bit color blend */
GAME_FN(0x51e000, THISCALL, uint32_t, Tinted555_Sub, (uint8_t *self, uint16_t *acc, uint32_t *color)) {
    uint32_t level = (uint32_t)*self << 8;
    uint32_t src = *color;
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t blue = mulTable[level + ((src >> 7) & 0xf8u)] & 0xf8u;
    uint32_t green = mulTable[level + ((src >> 2) & 0xf8u)] & 0xf8u;
    uint32_t red = mulTable[level + (((src & 0xffu) << 3) & 0xffu)];

    uint32_t rgb = (((blue << 5) | green) << 2) | (red >> 3);
    uint32_t nibble = (src >> 16) & 0xfu;
    uint32_t faded = ((const uint16_t *)0x0082ee04u)[(nibble << 16) + (rgb & 0xffffu)];
    uint32_t src555 = (nibble << 16) | faded;

    uint32_t dst = *acc;
    uint32_t notDst = ~dst;
    uint32_t diff = (((notDst ^ src555) & 0x7bdeu) + (notDst & src555) * 2u) >> 5;
    diff &= 0x421u;
    diff = (diff + 0x3defu) ^ 0x3defu;

    uint32_t result = (diff | dst) - (diff | src555);
    *acc = (uint16_t)result;
    return result;
}
