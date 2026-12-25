#include "../decomp.h"

/* low-24-bit key check, then blends dst through two byte tables and an xor mask */
typedef struct ColorTransformState {
    uint32_t tableRow; /* 0x00 */
    uint32_t keyXor;   /* 0x04 */
} ColorTransformState;
_Static_assert(offsetof(ColorTransformState, tableRow) == 0 &&
               offsetof(ColorTransformState, keyXor) == 4, "ColorTransformState");

GAME_FN(0x51e650, THISCALL, uint32_t, Tinted24_SubKeyed,
        (ColorTransformState *self, uint32_t *dst, const uint32_t *src))
{
    uint32_t u = *src;

    if (((self->keyXor ^ u) & 0x00ffffffu) == 0) {
        return u;
    }

    uint32_t row = self->tableRow << 8;
    uint8_t b0 = (uint8_t)u;
    uint8_t b1 = (uint8_t)(u >> 8);
    uint8_t b2 = (uint8_t)(u >> 16);

    uint8_t t0 = *(const uint8_t *)(ADDR(Pixel_MulTable) + row + b0);
    uint8_t t1 = *(const uint8_t *)(ADDR(Pixel_MulTable) + row + b1);
    uint8_t t2 = *(const uint8_t *)(ADDR(Pixel_MulTable) + row + b2);

    uint8_t c0 = *(const uint8_t *)(ADDR(Pixel_AlphaTable) + t0);
    uint8_t c1 = *(const uint8_t *)(ADDR(Pixel_AlphaTable) + t1);
    uint8_t c2 = *(const uint8_t *)(ADDR(Pixel_AlphaTable) + t2);

    uint32_t y = (uint32_t)c0 | ((uint32_t)c1 << 8) | ((uint32_t)c2 << 16);
    uint32_t x = (*dst) & 0x00ffffffu;

    uint32_t inv = ~x;
    uint32_t d = ((inv ^ y) & 0x00fefefeu) + ((inv & y) * 2u);
    d >>= 8;
    d &= 0x00010101u;
    d += 0x007f7f7fu;
    d ^= 0x007f7f7fu;

    uint32_t result = (x | d) - (y | d);

    *(uint16_t *)dst = (uint16_t)result;
    *((uint8_t *)dst + 2) = (uint8_t)(result >> 16);

    return result >> 16;
}
