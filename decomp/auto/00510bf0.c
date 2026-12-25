#include "../decomp.h"

/* Subtracts the other pixel from *self channel by channel, clamping each at zero */
GAME_FN(0x510bf0, THISCALL, void, Pixel32_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t src = *self;
    uint32_t dst = *other;
    uint32_t not_src = ~src;

    uint32_t v = (((not_src ^ dst) & 0xfefefe) + (not_src & dst) * 2) >> 8 & 0x10101;
    v = (v + 0x7f7f7f) ^ 0x7f7f7f;

    *self = (v | src) - (v | dst);
}
