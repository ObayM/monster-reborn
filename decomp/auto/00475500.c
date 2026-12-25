#include "../decomp.h"

/* updates internal state/counters based on mode and remaining count */
GAME_FN(0x475500, THISCALL, uint32_t, NewBadge_Update, (uint8_t *self)) {
    uint32_t state = FIELD(uint32_t, self, 0x28);
    if (state != 1)
        return state - 1;

    uint32_t remain = FIELD(uint32_t, self, 0x38);
    if (remain != 0) {
        uint32_t v = remain - 1;
        FIELD(uint32_t, self, 0x38) = v;
        if ((int32_t)v <= 0) {
            FIELD(uint32_t, self, 0x38) = 0;
            return 0;
        }
        v = v - 1;
        FIELD(uint32_t, self, 0x38) = v;
        FIELD(uint32_t, self, 0x38) = v;
        return v;
    }

    FIELD(uint32_t, self, 0x38) = FIELD(uint32_t, self, 0x3c);
    uint32_t mode = FIELD(uint32_t, self, 0x24);

    if (mode == 0) {
        uint32_t idx = FIELD(uint32_t, self, 0x30);
        uint32_t max = FIELD(uint32_t, self, 0x34);
        idx = idx + 1;
        FIELD(uint32_t, self, 0x30) = idx;
        if (idx != max)
            return idx;
        FIELD(uint32_t, self, 0x30) = 0;
        return idx;
    }

    if (mode == 1) {
        FIELD(uint32_t, self, 0x28) = 2;
        return 0;
    }

    if (mode != 2)
        return mode - 2;

    uint32_t idx = FIELD(uint32_t, self, 0x30);
    uint32_t max = FIELD(uint32_t, self, 0x34);
    idx = idx + 1;
    FIELD(uint32_t, self, 0x30) = idx;
    if ((int32_t)idx >= (int32_t)max) {
        FIELD(uint32_t, self, 0x30) = max;
        return max;
    }
    idx = idx + 1;
    FIELD(uint32_t, self, 0x30) = idx;
    FIELD(uint32_t, self, 0x30) = idx;
    return idx;
}
