#include "../decomp.h"

/* blends three bytes of this with another buffer via a 64K lookup table */
GAME_FN(0x4db5a0, THISCALL, uint8_t *, Pixel24_MixScaled, (uint8_t *self, uint8_t *other, uint32_t scale1, uint32_t scale2)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t off1 = scale1 << 8;
    uint32_t off2 = scale2 << 8;

    uint8_t s0 = self[0], s1 = self[1], s2 = self[2];
    uint8_t o0 = other[0], o1 = other[1], o2 = other[2];

    uint8_t r1 = (uint8_t)(tbl[off1 + o1] + tbl[off2 + s1]);
    uint8_t r0 = (uint8_t)(tbl[off1 + o0] + tbl[off2 + s0]);
    uint8_t r2 = (uint8_t)(tbl[off1 + o2] + tbl[off2 + s2]);

    self[1] = r1;
    self[2] = r2;
    self[0] = r0;
    return self;
}
