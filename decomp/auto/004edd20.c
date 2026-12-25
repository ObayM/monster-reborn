#include "../decomp.h"

/* blends a 32-bit pixel toward the source through the multiply tables and clears the alpha byte */
GAME_FN(0x4edd20, THISCALL, void, Pixel32_MixOwnTwoLevelsBgr, (uint8_t *self, const uint8_t *src, uint32_t srcLevel, uint32_t ownLevel)) {
    const uint8_t *mul = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);
    uint32_t srcRow = ((uint32_t)mul[((uint32_t)src[3] << 8) + srcLevel]) << 8;
    uint32_t ownRow = ((uint32_t)alphaTable[ownLevel]) << 8;

    self[0] = (uint8_t)(mul[srcRow + src[0]] + mul[ownRow + self[0]]);
    self[1] = (uint8_t)(mul[srcRow + src[1]] + mul[ownRow + self[1]]);
    self[2] = (uint8_t)(mul[srcRow + src[2]] + mul[ownRow + self[2]]);
    self[3] = 0;
}
