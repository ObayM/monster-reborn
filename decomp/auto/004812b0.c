#include "../decomp.h"

/* checks two resource counters against thresholds; returns 0 if both are at/above them, else 1 */
GAME_FN(0x4812b0, THISCALL, uint32_t, PhaseButtons_IsAnimating, (void *self)) {
    if ((int32_t)FIELD(uint32_t, self, 0x150) >= 0x200 &&
        (int32_t)FIELD(uint32_t, self, 0x14c) >= 0x80) {
        return 0;
    }
    return 1;
}
