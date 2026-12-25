#include "../decomp.h"

/* blends a 16-bit pixel toward another through a table picked by the selector nibble */
GAME_FN(0x4d65a0, THISCALL, uint32_t, Pixel555_Mix, (uint16_t *self, const uint16_t *other, uint32_t selector)) {
    const uint16_t *table = (const uint16_t *)ADDR(Pixel_Scale555);
    uint16_t a = *self;
    uint16_t b = *other;

    if (a != b) {
        uint32_t base = (selector & 0xf0) << 12;
        *self = (uint16_t)(table[(base ^ 0xf0000) + a] + table[base + b]);
    }
    return (uint32_t)(uintptr_t)self;
}
