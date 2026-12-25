#include "../decomp.h"

/* blends the pixel in a toward b through the mul and alpha tables, then zeroes the alpha byte */
GAME_FN(0x4edc90, THISCALL, uint8_t *, Pixel32_MixOwnTwoLevels,
        (uint8_t *a, uint8_t *b, uint32_t level, uint32_t alpha)) {
    const uint8_t *mul = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t mulRow = (uint32_t)mul[((uint32_t)b[3] << 8) + level] << 8;
    uint32_t alphaRow = (uint32_t)alphaTable[alpha] << 8;

    a[2] = (uint8_t)(mul[mulRow + b[2]] + mul[alphaRow + a[2]]);
    a[1] = (uint8_t)(mul[mulRow + b[1]] + mul[alphaRow + a[1]]);
    a[0] = (uint8_t)(mul[mulRow + b[0]] + mul[alphaRow + a[0]]);
    a[3] = 0;

    return a;
}
