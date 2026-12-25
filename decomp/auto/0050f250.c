#include "../decomp.h"

/* Subtracts the other pair of 555 pixels from *self channel by channel, clamping each at zero */
GAME_FN(0x50f250, THISCALL, void, PixelPair555_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t src = *self;
    uint32_t dst = *other;
    uint32_t not_src = ~src;

    uint32_t v = (((not_src ^ dst) & 0x7bde7bde) + (not_src & dst) * 2) >> 5 & 0x04210421;
    v = (v + 0x3def3def) ^ 0x3def3def;

    *self = (v | src) - (v | dst);
}
