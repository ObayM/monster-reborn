#include "../decomp.h"

/* adds per-channel deltas from a 512-byte-stride lookup table to a 3-byte color */
GAME_FN(0x4d6be0, THISCALL, uint32_t, Color_ApplyDeltaTable_4d6be0,
        (uint8_t *self, const uint8_t *other, uint32_t level))
{
    const uint8_t *table = (const uint8_t *)0x60ef03;
    uint32_t base = level << 9;
    uint32_t idx;

    idx = base + ((uint32_t)other[2] - (uint32_t)self[2]);
    self[2] = (uint8_t)(self[2] + table[idx]);

    idx = base + ((uint32_t)other[1] - (uint32_t)self[1]);
    self[1] = (uint8_t)(self[1] + table[idx]);

    idx = base + ((uint32_t)other[0] - (uint32_t)self[0]);
    self[0] = (uint8_t)(self[0] + table[idx]);

    return (uint32_t)(uintptr_t)self;
}
