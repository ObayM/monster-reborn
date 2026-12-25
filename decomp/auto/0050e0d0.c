#include "../pixels.h"

/* Multiplies the source pixel's red, green and blue by its alpha through the byte table, then subtracts it from *self with clamping */
GAME_FN(0x50e0d0, THISCALL, uint32_t, Pixel32_SubFaded, (uint32_t *self, const uint32_t *src)) {
    uint32_t packed = *src;
    uint32_t green = (packed >> 8) & 0xff;
    uint32_t blue = packed & 0xff;
    uint32_t high = packed >> 16;
    uint32_t red = high & 0xff;
    uint32_t alpha_row = high & 0xff00;

    uint32_t scaled_red = TAB8(MUL_TABLE, alpha_row + red);
    uint32_t scaled_green = TAB8(MUL_TABLE, alpha_row + green);
    uint32_t scaled_blue = TAB8(MUL_TABLE, alpha_row + blue);
    uint32_t scaled = scaled_red << 16 | scaled_blue | scaled_green << 8;

    uint32_t old = *self;
    uint32_t not_old = ~old;
    uint32_t v = ((not_old ^ scaled) & 0xfefefe) + (not_old & scaled) * 2;
    v = (v >> 8 & 0x10101) + 0x7f7f7f;
    v ^= 0x7f7f7f;

    *self = (v | old) - (v | scaled);
    return (uint32_t)self;
}
