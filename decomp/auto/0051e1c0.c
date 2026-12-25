#include "../decomp.h"

/* blends one 16-bit pixel through two indexed palette tables unless its low word matches the object's key */
GAME_FN(0x51e1c0, FASTCALL, void, Tinted565_AddKeyed, (uint8_t *self, uint32_t edx_unused, uint16_t *out, uint32_t *in))
{
    uint32_t v;
    uint32_t base;
    uint32_t a, b, c, packed, h;
    uint16_t t, oldout;
    uint32_t x;
    const uint8_t *tbl8 = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint16_t *tbl16 = (const uint16_t *)0x62ee04;

    if (FIELD(uint16_t, in, 0) == FIELD(uint16_t, self, 4))
        return;

    v = FIELD(uint32_t, in, 0);
    base = (uint32_t)FIELD(uint8_t, self, 0) << 8;

    a = tbl8[base + (((v >> 8) & 0xffu) & 0xf8u)] & 0xf8u;
    b = tbl8[base + ((v >> 3) & 0xfcu)] & 0xfcu;

    packed = ((a << 5) | b) << 3;
    c = (uint32_t)(tbl8[base + (((v & 0xffu) << 3) & 0xffu)] >> 3);
    packed |= c;

    h = (v >> 16) & 0xfu;
    t = tbl16[(h << 16) + packed];
    oldout = *out;

    x = ((uint32_t)(t ^ oldout) >> 1) & 0x7befu;
    x += (uint32_t)(t & oldout);
    x &= 0x8410u;
    x = (x + 0x3df0u) & 0xffffu;

    if (x & 0x8000u)
        x = (x >> 5) | 0xf800u;
    else
        x >>= 5;

    x &= 0xfbffu;
    x += 0x200u;
    x ^= 0x3efu;

    *out = (uint16_t)((((uint32_t)t - x) + (uint32_t)oldout) | x);
}
