#include "../decomp.h"

/* updates internal state/counters based on mode and remaining count */
GAME_FN(0x475500, THISCALL, uint32_t, NewBadge_Update, (uint8_t *self)) {
    uint32_t state = FIELD(uint32_t, self, 0x28);
    if (state != 1)
        return state - 1;

    uint32_t remain = FIELD(uint32_t, self, 0x38);
    if (remain != 0) {
        uint32_t left = remain - 1;
        FIELD(uint32_t, self, 0x38) = left;
        if ((int32_t)left <= 0) {
            FIELD(uint32_t, self, 0x38) = 0;
            return 0;
        }
        left--;
        FIELD(uint32_t, self, 0x38) = left;
        return left;
    }

    FIELD(uint32_t, self, 0x38) = FIELD(uint32_t, self, 0x3c);
    uint32_t mode = FIELD(uint32_t, self, 0x24);

    if (mode == 0) {
        uint32_t index = FIELD(uint32_t, self, 0x30) + 1;
        uint32_t count = FIELD(uint32_t, self, 0x34);
        FIELD(uint32_t, self, 0x30) = index;
        if (index != count)
            return index;
        FIELD(uint32_t, self, 0x30) = 0;
        return index;
    }

    if (mode == 1) {
        FIELD(uint32_t, self, 0x28) = 2;
        return 0;
    }

    if (mode != 2)
        return mode - 2;

    uint32_t index = FIELD(uint32_t, self, 0x30) + 1;
    uint32_t count = FIELD(uint32_t, self, 0x34);
    FIELD(uint32_t, self, 0x30) = index;
    if ((int32_t)index >= (int32_t)count) {
        FIELD(uint32_t, self, 0x30) = count;
        return count;
    }
    index++;
    FIELD(uint32_t, self, 0x30) = index;
    return index;
}
