#include "../decomp.h"

/* blends the color bytes of a 4-byte pixel toward another through a table, then clears the fourth byte */
GAME_FN(0x4d7790, THISCALL, uint32_t, Pixel32_Mix, (uint8_t *self, const uint8_t *other, uint32_t level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_DiffTable);
    uint32_t base = level << 9;

    self[2] = (uint8_t)(self[2] + table[base + other[2] - self[2]]);
    self[1] = (uint8_t)(self[1] + table[base + other[1] - self[1]]);
    uint8_t new0 = (uint8_t)(self[0] + table[base + other[0] - self[0]]);
    self[3] = 0;
    self[0] = new0;

    return (uint32_t)(uintptr_t)self;
}
