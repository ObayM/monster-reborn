#include "../decomp.h"

/* mixes three bytes of *self with *src through two 256-byte tables selected by args a and b */
GAME_FN(0x4dc750, THISCALL, void, Pixel32_MixScaledBgr, (uint8_t *self, const uint8_t *src, uint32_t a, uint32_t b)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t rowA = a << 8;
    uint32_t rowB = b << 8;
    uint8_t dest1 = self[1];

    self[0] = (uint8_t)(table[rowA + src[0]] + table[rowB + self[0]]);
    uint8_t dest2 = self[2];
    self[1] = (uint8_t)(table[rowA + src[1]] + table[rowB + dest1]);
    self[2] = (uint8_t)(table[rowA + src[2]] + table[rowB + dest2]);
    self[3] = 0;
}
