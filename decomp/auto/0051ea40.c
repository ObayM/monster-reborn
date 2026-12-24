#include "../decomp.h"

/* saturating per-channel subtraction of two 5-5-5 packed colors */
GAME_FN(0x51ea40, THISCALL, uint16_t *, Color555_Sub_51ea40, (uint16_t *self, uint16_t *other)) {
    uint32_t b = *other;
    uint32_t a = *self;

    uint16_t d1 = (uint16_t)(((a >> 7) & 0xf8) - ((b >> 7) & 0xf8));
    if (d1 > 0xff) d1 = 0;

    uint16_t d2 = (uint16_t)(((a >> 2) & 0xf8) - ((b >> 2) & 0xf8));
    if (d2 > 0xff) d2 = 0;

    uint16_t d3 = (uint16_t)(((uint8_t)((uint8_t)a << 3)) - ((uint8_t)((uint8_t)b << 3)));
    if (d3 > 0xff) d3 = 0;

    uint32_t v1 = d1 & 0xf8;
    uint32_t v2 = d2 & 0xf8;
    uint32_t v3 = d3 >> 3;

    *self = (uint16_t)(((((v1 << 5) | v2) << 2) | v3) & 0xffff);
    return self;
}
