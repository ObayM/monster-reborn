#include "../decomp.h"

/* expands a packed 15-bit RGB555 color into three bytes (R,G,B order: out[2], out[1], out[0]) */
GAME_FN(0x4c7780, THISCALL, uint32_t, RGB555ToRGB24_4c7780, (uint8_t *out, const uint16_t *in)) {
    uint16_t w = *in;
    uint8_t lo = *(const uint8_t *)in;
    uint8_t b0 = (uint8_t)(lo << 3);
    uint8_t b1 = (uint8_t)((w >> 2) & 0xf8);
    uint8_t b2 = (uint8_t)((w >> 7) & 0xf8);

    out[2] = b2;
    out[1] = b1;
    out[0] = b0;
    return (uint32_t)out;
}
