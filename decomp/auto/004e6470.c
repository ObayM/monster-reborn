#include "../decomp.h"

/* blends the RGBA bytes of self toward other using the game's 256x256 weighting table */
GAME_FN(0x4e6470, THISCALL, uint8_t *, Pixel32_CompositeBgr, (uint8_t *self, uint8_t *other))
{
    uint32_t sa = self[3];
    uint32_t oa = other[3];
    uint32_t t = *(const uint8_t *)(0xa2ef03u + ((sa << 8) - oa));
    uint32_t sum = t + oa;

    self[3] = (uint8_t)sum;

    if (sum != 0) {
        uint32_t row_other = ((oa * 255u) / sum) << 8;
        uint32_t row_self = ((t * 255u) / sum) << 8;

        uint32_t s0 = self[0];
        uint32_t o0 = other[0];
        uint8_t r0 = (uint8_t)(
            *(const uint8_t *)(ADDR(Pixel_MulTable) + row_other + o0) +
            *(const uint8_t *)(ADDR(Pixel_MulTable) + row_self + s0));
        uint32_t s1 = self[1];
        self[0] = r0;

        uint32_t o1 = other[1];
        uint8_t r1 = (uint8_t)(
            *(const uint8_t *)(ADDR(Pixel_MulTable) + row_other + o1) +
            *(const uint8_t *)(ADDR(Pixel_MulTable) + row_self + s1));
        uint32_t s2 = self[2];
        self[1] = r1;

        uint32_t o2 = other[2];
        uint8_t r2 = (uint8_t)(
            *(const uint8_t *)(ADDR(Pixel_MulTable) + row_other + o2) +
            *(const uint8_t *)(ADDR(Pixel_MulTable) + row_self + s2));
        self[3] = 0xff;
        self[2] = r2;
    }

    return self;
}
