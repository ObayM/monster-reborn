#include "../decomp.h"

/* returns whether the current mode/state passes a set of size-range checks */
GAME_FN(0x4671b0, THISCALL, uint32_t, DeckTable_HasBadSize, (uint8_t *self)) {
    uint32_t mode = FIELD(uint32_t, self, 0x8ec);

    if (mode == 0) {
        uint32_t p = FIELD(uint32_t, self, 0x24);
        if (p != 0) {
            int32_t d = (int32_t)((FIELD(uint32_t, self, 0x28) - p) & 0xfffffff0u);
            if (d > 0x500) return 1;
        }

        p = FIELD(uint32_t, self, 0x24);
        if (p == 0) return 1;
        {
            int32_t d = (int32_t)((FIELD(uint32_t, self, 0x28) - p) & 0xfffffff0u);
            if (d < 0x280) return 1;
        }

        p = FIELD(uint32_t, self, 0x34);
        if (p != 0) {
            int32_t d = (int32_t)((FIELD(uint32_t, self, 0x38) - p) & 0xfffffff0u);
            if (d > 0xf0) return 1;
        }

        p = FIELD(uint32_t, self, 0x44);
        if (p == 0) return 0;
        {
            int32_t d = (int32_t)((FIELD(uint32_t, self, 0x48) - p) & 0xfffffff0u);
            if (d > 0xf0) return 1;
        }
        return 0;
    }

    if (mode == 1) {
        uint32_t q = FIELD(uint32_t, self, 0xa5c);
        if (FIELD(uint32_t, (uint8_t *)q, 0x9c) != 0) return 1;
    }
    return 0;
}
