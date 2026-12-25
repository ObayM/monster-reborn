#include "../decomp.h"

/* adjusts a bounded counter and resets related state when it enters from a non-positive value */
GAME_FN(0x476d20, THISCALL, uint32_t, SideBalance_Add, (void *self, int32_t delta)) {
    uint32_t old = FIELD(uint32_t, self, 0x9c);
    uint32_t sum = old + (uint32_t)delta;

    if ((int32_t)sum <= 0xf) {
        if ((int32_t)old <= 0 && (int32_t)sum >= 0) {
            uint32_t v = FIELD(uint32_t, self, 0x228);
            FIELD(uint32_t, self, 0x22c) = v;
            v = (v - 1u) & 1u;
            FIELD(uint32_t, self, 0x228) = v;

            CALL(SideBalance_SetPanel, self, 0u, (sum == 0) ? 3u : 2u);

            uint32_t cur = FIELD(uint32_t, self, 0x9c);
            CALL(SideBalance_SetPanel, self, 1u, (cur == 0) ? 6u : 7u);

            FIELD(uint32_t, self, 0xa4) = 0u;
        }

        uint32_t cur = FIELD(uint32_t, self, 0x9c);
        FIELD(uint32_t, self, 0xa0) = cur;
        uint32_t nv = cur + (uint32_t)delta;
        FIELD(uint32_t, self, 0x9c) = nv;
        return nv;
    }

    return old;
}
