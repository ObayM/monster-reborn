#include "../decomp.h"

/* Combines two 16-bit values through a lookup table using a selector nibble. */
GAME_FN(0x4d65a0, THISCALL, uint32_t, sub_4d65a0_ADDR, (uint16_t *self, const uint16_t *other, uint32_t selector)) {
    uint16_t a = *self;
    uint16_t b = *other;
    if (a != b) {
        uint32_t base = (selector & 0xf0u) << 12;
        uint32_t idx1 = (base ^ 0xf0000u) + (uint32_t)a;
        uint32_t idx2 = base + (uint32_t)b;
        const uint16_t *table = (const uint16_t *)0x82ee04;
        uint16_t result = table[idx1];
        result = (uint16_t)(result + table[idx2]);
        *self = result;
    }
    return (uint32_t)(uintptr_t)self;
}
