#include "../decomp.h"

/* fades src through a table row, then blends it in place with the existing 24-bit color */
GAME_FN(0x500400, THISCALL, uint8_t *, Pixel24_AddFaded, (uint8_t *self, const uint8_t *src)) {
    const uint8_t *table = Pixel_MulTable;
    uint32_t current = *(const uint32_t *)self & 0xffffff;
    uint32_t row = (uint32_t)src[3] << 8;
    uint32_t tint = table[row + src[0]] | (table[row + src[1]] << 8) | (table[row + src[2]] << 16);
    uint32_t t = ((((tint ^ current) & 0xfefefe) + (tint & current) * 2) >> 8) & 0x10101;
    t = (t + 0x7f7f7f) ^ 0x7f7f7f;
    uint32_t result = ((tint - t) + current) | t;

    *(uint16_t *)self = (uint16_t)result;
    self[2] = (uint8_t)(result >> 16);
    return self;
}
