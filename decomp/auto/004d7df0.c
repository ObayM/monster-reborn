#include "../decomp.h"

/* blends the color bytes of a 4-byte pixel toward another through a table, then clears the fourth byte */
GAME_FN(0x4d7df0, THISCALL, uint32_t, Pixel32_MixBgr, (uint8_t *self, const uint8_t *src, int32_t level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_DiffTable);
    uint32_t base = (uint32_t)level << 9;

    self[0] = (uint8_t)(self[0] + table[base + src[0] - self[0]]);
    self[1] = (uint8_t)(self[1] + table[base + src[1] - self[1]]);
    uint8_t new2 = (uint8_t)(self[2] + table[base + src[2] - self[2]]);
    self[3] = 0;
    self[2] = new2;

    return (uint32_t)(uintptr_t)self;
}
