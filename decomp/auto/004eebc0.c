#include "../decomp.h"

/* updates a 16-bit word in place using a bit-mixed transform of itself and another word */
GAME_FN(0x4eebc0, THISCALL, uint32_t, Pixel565_SubSat, (uint16_t *self, uint16_t *param))
{
    uint16_t a = *self;
    uint16_t b = *param;

    uint32_t d1 = (~(uint32_t)a >> 1) & 0x7befu;
    uint32_t d2 = ((uint32_t)b >> 1) & 0x7befu;
    uint16_t nota = (uint16_t)(~a);

    uint16_t t = (uint16_t)(((d1 ^ d2) + ((uint32_t)nota & (uint32_t)b)) & 0x8410u);
    uint16_t x = (uint16_t)(t + 0x3df0u);

    uint16_t shifted = (x & 0x8000u) ? (uint16_t)((x >> 5) | 0xf800u) : (uint16_t)(x >> 5);
    uint32_t u = (uint32_t)(shifted & 0xfbffu);
    uint16_t v = (uint16_t)(((u + 0x200u) ^ 0x3efu));

    *self = (uint16_t)((uint16_t)(v | a) - (uint16_t)(v | b));

    return (uint32_t)self;
}
