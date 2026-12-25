#include "../decomp.h"

/* expands a packed 15-bit RGB555 color into the three bytes of a 24-bit pixel, red last */
GAME_FN(0x4c7780, THISCALL, uint32_t, Pixel24_Bgr555, (uint8_t *out, const uint16_t *in)) {
    uint16_t color = *in;
    uint8_t blue = *(const uint8_t *)in << 3;
    uint8_t green = (color >> 2) & 0xf8;
    uint8_t red = (color >> 7) & 0xf8;

    out[2] = red;
    out[1] = green;
    out[0] = blue;
    return (uint32_t)out;
}
