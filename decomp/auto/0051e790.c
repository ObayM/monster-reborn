#include "../decomp.h"

/* saturating RGB565 color addition: *self += *other, per channel */
GAME_FN(0x51e790, THISCALL, uint16_t*, Color_AddSat565_51e790, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;

    uint32_t r = ((a >> 8) & 0xf8u) + ((b >> 8) & 0xf8u);
    if (r > 0xffu) r = 0xffu;
    r &= 0xf8u;

    uint32_t g = ((a >> 3) & 0xfcu) + ((b >> 3) & 0xfcu);
    if (g > 0xffu) g = 0xffu;
    g &= 0xfcu;

    uint32_t ba = ((a & 0xffu) << 3) & 0xffu;
    uint32_t bb = ((b & 0xffu) << 3) & 0xffu;
    uint32_t blue = ba + bb;
    if (blue > 0xffu) blue = 0xffu;
    blue >>= 3;

    *self = (uint16_t)((((r << 5) | g) << 3) | blue);
    return self;
}
