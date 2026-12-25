#include "../decomp.h"

/* expands a 565 pixel into blue, green, red and opaque, returning the destination pointer */
GAME_FN(0x4c76c0, THISCALL, uint32_t, Pixel32_Bgr565, (uint8_t *dst, const uint16_t *src)) {
    uint8_t lo = *(const uint8_t *)src;
    uint16_t v = *src;
    uint8_t blue = (uint8_t)(lo << 3);
    uint8_t green = (uint8_t)((v >> 3) & 0xfc);
    uint8_t red = (uint8_t)((v >> 8) & 0xf8);

    dst[1] = green;
    dst[2] = red;
    dst[0] = blue;
    dst[3] = 0;
    return (uint32_t)dst;
}
