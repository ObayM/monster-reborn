#include "../decomp.h"

/* transforms a 24-bit RGB value through lookup tables and blends it into an output pixel */
GAME_FN(0x51e0d0, THISCALL, uint32_t, Tinted24_Sub,
        (const uint32_t *self, uint8_t *out, const uint32_t *in))
{
    const uint8_t *t1 = &GAME_VAR(uint8_t, ADDR(Pixel_MulTable));
    const uint8_t *t2 = &GAME_VAR(uint8_t, ADDR(Pixel_AlphaTable));
    uint32_t v = *in;
    uint32_t base = self[0] << 8;
    uint32_t b0 = t1[base + (v & 0xffu)];
    uint32_t b1 = t1[base + ((v >> 8) & 0xffu)];
    uint32_t b2 = t1[base + ((v >> 16) & 0xffu)];
    uint32_t c = (uint32_t)t2[b0] |
                 ((uint32_t)t2[b1] << 8) |
                 ((uint32_t)t2[b2] << 16);

    uint32_t a = FIELD(uint32_t, out, 0) & 0xffffffu;
    uint32_t inv = ~a;
    uint32_t t = ((inv ^ c) & 0xfefefeu) + ((inv & c) << 1);
    t = (t >> 8) & 0x010101u;
    t = (t + 0x7f7f7fu) ^ 0x7f7f7fu;

    uint32_t result = (a | t) - (c | t);

    FIELD(uint16_t, out, 0) = (uint16_t)result;
    FIELD(uint8_t, out, 2) = (uint8_t)(result >> 16);
    return result >> 16;
}
