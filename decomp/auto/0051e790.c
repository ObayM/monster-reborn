#include "../decomp.h"

static uint32_t clamp8(uint32_t sum) { return sum > 0xff ? 0xff : sum; }

/* saturating RGB565 color addition: *self += *other, per channel */
GAME_FN(0x51e790, THISCALL, uint16_t*, Color565_AddSat, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;

    uint32_t red = clamp8(((a >> 8) & 0xf8) + ((b >> 8) & 0xf8)) & 0xf8;
    uint32_t green = clamp8(((a >> 3) & 0xfc) + ((b >> 3) & 0xfc)) & 0xfc;
    uint32_t blue = clamp8((((a & 0xff) << 3) & 0xff) + (((b & 0xff) << 3) & 0xff)) >> 3;

    *self = (uint16_t)((red << 8) | (green << 3) | blue);
    return self;
}
