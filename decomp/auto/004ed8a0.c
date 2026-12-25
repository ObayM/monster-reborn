#include "../decomp.h"

/* adjusts the RGB bytes of a 4-byte color using lookup tables and clears the alpha byte */
GAME_FN(0x4ed8a0, THISCALL, uint32_t, Pixel32_MixOwnAlphaBgr, (uint8_t *self, const uint8_t *src, uint32_t index)) {
    uint32_t v = *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + ((uint32_t)src[3] << 8) + index);
    uint32_t blk = v << 9;

    uint8_t t0 = self[0];
    uint8_t s0 = src[0];
    uint8_t r0 = *(const uint8_t *)(uintptr_t)(0x60ef03u + blk + (uint32_t)((int32_t)s0 - (int32_t)t0));
    r0 = (uint8_t)(r0 + t0);

    uint8_t t1 = self[1];
    self[0] = r0;
    uint8_t s1 = src[1];
    uint8_t r1 = *(const uint8_t *)(uintptr_t)(0x60ef03u + blk + (uint32_t)((int32_t)s1 - (int32_t)t1));
    r1 = (uint8_t)(r1 + t1);

    uint8_t t2 = self[2];
    self[1] = r1;
    uint8_t s2 = src[2];
    uint8_t r2 = *(const uint8_t *)(uintptr_t)(0x60ef03u + blk + (uint32_t)((int32_t)s2 - (int32_t)t2));
    r2 = (uint8_t)(r2 + t2);

    self[3] = 0;
    self[2] = r2;

    return (uint32_t)(uintptr_t)self;
}
