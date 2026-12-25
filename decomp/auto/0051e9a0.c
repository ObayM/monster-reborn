#include "../decomp.h"

/* component-wise positive RGB565 difference of two colors, stored into the first */
GAME_FN(0x51e9a0, THISCALL, uint16_t *, Color565_SubSat, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;

    uint32_t red = ((a >> 8) & 0xf8) - ((b >> 8) & 0xf8);
    if ((uint16_t)red > 0xff) red = 0;

    uint32_t green = ((a >> 3) & 0xfc) - ((b >> 3) & 0xfc);
    if ((uint16_t)green > 0xff) green = 0;

    uint32_t blue = (((a & 0xff) << 3) & 0xff) - (((b & 0xff) << 3) & 0xff);
    if ((uint16_t)blue > 0xff) blue = 0;

    *self = (uint16_t)(((((red & 0xf8) << 5) | (green & 0xfc)) << 3) | ((blue >> 3) & 0x1f));
    return self;
}
