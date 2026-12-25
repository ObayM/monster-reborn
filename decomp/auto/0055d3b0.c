#include "../decomp.h"

/* base constructor wrapper; optionally frees self via 0x54a2d0 when flags bit 0 is set */
GAME_FN(0x55d3b0, THISCALL, uint32_t, sub_55d3b0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Release_411a90, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
