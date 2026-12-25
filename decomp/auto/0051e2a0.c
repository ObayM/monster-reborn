#include "../pixels.h"

/* Blends a 16-bit value through lookup tables, skipping when the key matches self+4. */
GAME_FN(0x51e2a0, THISCALL, uint32_t, Tinted555_AddKeyed, (uint8_t *self, uint16_t *acc, uint32_t *color)) {
    if (*(const uint16_t *)color == FIELD(uint16_t, self, 4))
        return (uint32_t)(uintptr_t)color;

    uint32_t src = *color;
    uint32_t level = (uint32_t)*self << 8;
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t blue = mulTable[level + ((src >> 7) & 0xf8u)] & 0xf8u;
    uint32_t green = mulTable[level + ((src >> 2) & 0xf8u)] & 0xf8u;
    uint32_t red = mulTable[level + (((src & 0xffu) << 3) & 0xffu)];

    uint32_t rgb = (((blue << 5) | green) << 2) | (red >> 3);
    rgb &= 0xffffu;

    uint32_t nibble = (src >> 16) & 0xfu;
    uint16_t faded = ((const uint16_t *)0x82ee04u)[(nibble << 16) + rgb];

    uint16_t dst = *acc;
    uint32_t sum = (((uint32_t)(faded ^ dst) & 0x7bdeu) + ((uint32_t)(faded & dst) << 1)) >> 5;
    sum &= 0x421u;
    sum = (sum + 0x3defu) ^ 0x3defu;

    uint32_t result = ((uint32_t)faded - sum + (uint32_t)dst) | sum;
    *acc = (uint16_t)result;
    return result;
}
