#include "../decomp.h"

/* Swapped-channel byte difference of two 4-byte records; results > 0xff become 0. */
GAME_FN(0x506890, THISCALL, uint8_t *, Pixel32_SubSatSwapped, (uint8_t *self, uint8_t *other)) {
    uint32_t d0 = (uint16_t)((uint32_t)self[0] - (uint32_t)other[2]);
    uint32_t d1 = (uint16_t)((uint32_t)self[1] - (uint32_t)other[1]);
    uint32_t d2 = (uint16_t)((uint32_t)self[2] - (uint32_t)other[0]);
    if (d0 > 0xff) d0 = 0;
    if (d1 > 0xff) d1 = 0;
    if (d2 > 0xff) d2 = 0;
    self[1] = (uint8_t)d1;
    self[0] = (uint8_t)d0;
    self[2] = (uint8_t)d2;
    self[3] = 0;
    return self;
}
