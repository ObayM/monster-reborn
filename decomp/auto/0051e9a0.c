#include "../decomp.h"

/* component-wise positive RGB565 difference of two colors, stored into the first */
GAME_FN(0x51e9a0, THISCALL, uint16_t *, Color565_PosSub_51e9a0, (uint16_t *self, uint16_t *other)) {
    uint32_t selfVal = *self;
    uint32_t otherVal = *other;

    uint32_t d0 = ((selfVal >> 8) & 0xf8) - ((otherVal >> 8) & 0xf8);
    if ((uint16_t)d0 > 0xff) d0 = 0;

    uint32_t d1 = ((selfVal >> 3) & 0xfc) - ((otherVal >> 3) & 0xfc);
    if ((uint16_t)d1 > 0xff) d1 = 0;

    uint32_t d2 = (((selfVal & 0xff) << 3) & 0xff) - (((otherVal & 0xff) << 3) & 0xff);
    if ((uint16_t)d2 > 0xff) d2 = 0;

    *self = (uint16_t)(((((d0 & 0xf8) << 5) | (d1 & 0xfc)) << 3) | ((d2 >> 3) & 0x1f));
    return self;
}
