#include "../decomp.h"

/* blends two packed 24-bit color values and writes the 24-bit result into this */
GAME_FN(0x4f86a0, THISCALL, uint32_t, Pixel24_AddSat, (uint32_t *self, const uint32_t *other)) {
    uint32_t a = self[0] & 0xffffff;
    uint32_t b = other[0] & 0xffffff;
    uint32_t t = (((b ^ a) & 0xfefefe) + (b & a) * 2) >> 8;
    t &= 0x10101;
    t = (t + 0x7f7f7f) ^ 0x7f7f7f;
    uint32_t r = (b - t + a) | t;

    FIELD(uint16_t, self, 0) = (uint16_t)r;
    FIELD(uint8_t, self, 2) = (uint8_t)(r >> 16);
    return (uint32_t)self;
}
