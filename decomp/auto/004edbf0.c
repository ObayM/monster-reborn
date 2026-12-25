#include "../decomp.h"

/* transforms a 3-byte color through two lookup tables and stores the result in self */
GAME_FN(0x4edbf0, THISCALL, uint8_t *, Pixel24_MixOwnTwoLevels, (uint8_t *self, uint8_t *src, uint32_t arg2, uint32_t arg3)) {
    const uint8_t *tbl1 = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *tbl2 = (const uint8_t *)ADDR(Pixel_AlphaTable);
    uint32_t base1 = (uint32_t)tbl1[(uint32_t)src[3] * 0x100u + arg2] << 8;
    uint32_t base2 = (uint32_t)tbl2[arg3] << 8;
    uint8_t sum1 = (uint8_t)(tbl1[base1 + src[1]] + tbl1[base2 + self[1]]);
    uint8_t sum2 = (uint8_t)(tbl1[base1 + src[2]] + tbl1[base2 + self[2]]);
    uint8_t sum0 = (uint8_t)(tbl1[base1 + src[0]] + tbl1[base2 + self[0]]);

    self[1] = sum1;
    self[0] = sum0;
    self[2] = sum2;
    return self;
}
