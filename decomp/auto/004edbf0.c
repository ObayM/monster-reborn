#include "../decomp.h"

/* blends each channel of self toward src through the mul and alpha tables and stores it back */
GAME_FN(0x4edbf0, THISCALL, uint8_t *, Pixel24_MixOwnTwoLevels, (uint8_t *self, uint8_t *src, uint32_t level, uint32_t alpha)) {
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);
    uint32_t srcBase = (uint32_t)mulTable[(uint32_t)src[3] * 0x100u + level] << 8;
    uint32_t alphaBase = (uint32_t)alphaTable[alpha] << 8;
    uint8_t sumGreen = (uint8_t)(mulTable[srcBase + src[1]] + mulTable[alphaBase + self[1]]);
    uint8_t sumBlue = (uint8_t)(mulTable[srcBase + src[2]] + mulTable[alphaBase + self[2]]);
    uint8_t sumRed = (uint8_t)(mulTable[srcBase + src[0]] + mulTable[alphaBase + self[0]]);

    self[1] = sumGreen;
    self[0] = sumRed;
    self[2] = sumBlue;
    return self;
}
