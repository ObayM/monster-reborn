#include "../decomp.h"

/* blends two 8-bit palette colors using row lookups and writes the result */
GAME_FN(0x4edd20, THISCALL, void, Pixel32_MixOwnTwoLevelsBgr, (uint8_t *self, const uint8_t *src, uint32_t arg2, uint32_t arg3)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t row1 = ((uint32_t)table[((uint32_t)src[3] << 8) + arg2]) << 8;
    uint32_t row2 = ((uint32_t)((const uint8_t *)0xa3ed04)[arg3]) << 8;
    uint8_t v;

    v = (uint8_t)(table[row1 + src[0]] + table[row2 + self[0]]);
    self[0] = v;

    v = (uint8_t)(table[row1 + src[1]] + table[row2 + self[1]]);
    self[1] = v;

    v = (uint8_t)(table[row1 + src[2]] + table[row2 + self[2]]);
    self[2] = v;

    self[3] = 0;
}
