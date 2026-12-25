#include "../decomp.h"

/* subtracts a faded copy of the source pixel from the destination, unless the source matches the key colour */
GAME_FN(0x51dde0, THISCALL, void, Keyed555_SubFaded, (uint16_t *self, uint16_t *dest, uint16_t *src)) {
    const uint16_t *fadeTable = (const uint16_t *)ADDR(Pixel_Scale555);

    uint16_t key = src[0];
    if (key == *self)
        return;

    /* the byte after the colour picks one of 16 fade banks */
    uint32_t bank = (uint32_t)(FIELD(uint8_t, src, 2) & 0xf) << 16;
    uint32_t faded = fadeTable[bank + key];
    uint32_t pixel = *dest;

    uint32_t inverted = ~pixel;
    uint32_t mask = ((inverted ^ faded) & 0x7bde) + ((inverted & faded) << 1);
    mask = (mask >> 5) & 0x421;
    mask = (mask + 0x3def) ^ 0x3def;

    *dest = (uint16_t)((mask | pixel) - (mask | faded));
}
