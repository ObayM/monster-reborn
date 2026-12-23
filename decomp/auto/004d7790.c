#include "../decomp.h"

/* blends a 4-byte color entry toward another using a table selected by an index */
GAME_FN(0x4d7790, THISCALL, uint32_t, BlendColor_4d7790,
        (uint8_t *self, const uint8_t *other, uint32_t tableIndex))
{
    uint32_t offset = tableIndex << 9;
    uint8_t c, d;

    c = self[2];
    d = other[2];
    self[2] = (uint8_t)(*(const uint8_t *)(uint32_t)(
        0x0060ef03u + offset + ((uint32_t)d - (uint32_t)c)) + c);

    c = self[1];
    d = other[1];
    self[1] = (uint8_t)(*(const uint8_t *)(uint32_t)(
        0x0060ef03u + offset + ((uint32_t)d - (uint32_t)c)) + c);

    c = self[0];
    d = other[0];
    d = (uint8_t)(*(const uint8_t *)(uint32_t)(
        0x0060ef03u + offset + ((uint32_t)d - (uint32_t)c)) + c);

    self[3] = 0;
    self[0] = d;

    return (uint32_t)self;
}
