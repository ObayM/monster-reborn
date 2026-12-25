#include "../decomp.h"

/* Per-byte saturating add of two packed pairs of RGB555 pixels, written back into *self */
GAME_FN(0x501ca0, THISCALL, uint32_t, PixelPair555_AddSat, (uint32_t *self, uint32_t *other)) {
    uint32_t pair = *other;
    uint32_t held = *self;

    uint32_t carry = (((pair ^ held) & 0x7bde7bde) + (pair & held) * 2) >> 5 & 0x04210421;
    carry = (carry + 0x3def3def) ^ 0x3def3def;

    *self = (pair - carry) + held | carry;
    return (uint32_t)self;
}
