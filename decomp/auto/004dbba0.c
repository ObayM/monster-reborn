#include "../decomp.h"

/* adds two 3-byte values (self and arg1) bytewise via the 64K lookup table at Pixel_MulTable, using arg2/arg3 as high index bytes */
GAME_FN(0x4dbba0, THISCALL, uint32_t, Pixel24_MixScaledBgr, (uint8_t *self, const uint8_t *arg1, int32_t arg2, int32_t arg3)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t off1 = (uint32_t)arg2 << 8;
    uint32_t off2 = (uint32_t)arg3 << 8;

    uint8_t r1 = (uint8_t)(tbl[off1 + arg1[1]] + tbl[off2 + self[1]]);
    uint8_t r2 = (uint8_t)(tbl[off1 + arg1[2]] + tbl[off2 + self[2]]);
    uint8_t r0 = (uint8_t)(tbl[off1 + arg1[0]] + tbl[off2 + self[0]]);

    self[1] = r1;
    self[0] = r0;
    self[2] = r2;
    return (uint32_t)(uintptr_t)self;
}
