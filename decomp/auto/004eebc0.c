#include "../decomp.h"

/* Subtracts one packed 565 pixel from another, channel by channel, clamping each at zero */
GAME_FN(0x4eebc0, THISCALL, uint32_t, Pixel565_SubSat, (uint16_t *self, uint16_t *param))
{
    uint16_t minuend = *self;
    uint16_t subtrahend = *param;

    uint32_t half_minuend = (~(uint32_t)minuend >> 1) & 0x7bef;
    uint32_t half_subtrahend = ((uint32_t)subtrahend >> 1) & 0x7bef;
    uint16_t not_minuend = ~minuend;

    uint16_t clamp = (uint16_t)(((half_minuend ^ half_subtrahend) + (not_minuend & subtrahend)) & 0x8410);
    uint16_t shifted = clamp + 0x3df0;

    shifted = (shifted & 0x8000) ? (uint16_t)((shifted >> 5) | 0xf800) : (uint16_t)(shifted >> 5);
    uint16_t mask = (uint16_t)(((shifted & 0xfbff) + 0x200) ^ 0x3ef);

    *self = (mask | minuend) - (mask | subtrahend);
    return (uint32_t)self;
}
