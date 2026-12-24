#include "../decomp.h"

/* converts a 16-bit color value into four output bytes (RGB plus zero) */
GAME_FN(0x4c7700, THISCALL, uint8_t *, Color_Unpack16_4c7700, (uint8_t *dst, const uint16_t *src)) {
    uint16_t w = *src;
    uint8_t blue = (uint8_t)(((uint8_t)w) << 3);
    uint8_t green = (uint8_t)((w >> 3) & 0xfc);
    uint8_t red = (uint8_t)((w >> 8) & 0xf8);

    dst[1] = green;
    dst[0] = red;
    dst[2] = blue;
    dst[3] = 0;
    return dst;
}
