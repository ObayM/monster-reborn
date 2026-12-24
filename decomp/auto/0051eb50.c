#include "../decomp.h"

/* computes per-channel unsigned difference of two RGB triplets, clamping negatives to 0, then sets alpha to 0xff */
GAME_FN(0x51eb50, THISCALL, void, Rgb_SubClamp_51eb50, (uint8_t *self, uint8_t *other)) {
    uint16_t d0 = (uint16_t)(self[0] - other[0]);
    uint16_t d1 = (uint16_t)(self[1] - other[1]);
    uint16_t d2 = (uint16_t)(self[2] - other[2]);
    if (d0 > 0xff) d0 = 0;
    if (d1 > 0xff) d1 = 0;
    if (d2 > 0xff) d2 = 0;
    self[1] = (uint8_t)d1;
    self[0] = (uint8_t)d0;
    self[2] = (uint8_t)d2;
    self[3] = 0xff;
}
