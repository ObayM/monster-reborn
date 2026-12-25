#include "../decomp.h"

/* Subtracts the other 555 pixel from *self channel by channel, clamping each at zero */
GAME_FN(0x50b3e0, THISCALL, uint32_t, Pixel555_SubSat, (uint16_t *self, uint16_t *arg)) {
    uint32_t src = *self;
    uint32_t dst = *arg;
    uint32_t not_src = ~src;

    uint32_t v = (((not_src ^ dst) & 0x7bde) + (not_src & dst) * 2) >> 5 & 0x421;
    v = (v + 0x3def) ^ 0x3def;

    *self = (uint16_t)((v | src) - (v | dst));
    return (uint32_t)(uintptr_t)self;
}
