#include "../decomp.h"

/* adjusts a countdown field at 0x9c and fires state-transition callbacks when it crosses zero */
GAME_FN(0x476db0, THISCALL, uint32_t, SideBalance_Subtract, (uint8_t *self, int32_t param)) {
    int32_t cur = FIELD(int32_t, self, 0x9c);
    uint32_t diffu = (uint32_t)cur - (uint32_t)param;
    int32_t diff = (int32_t)diffu;

    if (diff >= -15) {
        if (cur >= 0 && diff <= 0) {
            int32_t v = FIELD(int32_t, self, 0x228);
            FIELD(int32_t, self, 0x22c) = v;
            FIELD(int32_t, self, 0x228) = (int32_t)(((uint32_t)v - 1u) & 1u);
            CALL(SideBalance_SetPanel, self, 0, (diff == 0) ? 3 : 4);
            int32_t c = FIELD(int32_t, self, 0x9c);
            CALL(SideBalance_SetPanel, self, 1, (c == 0) ? 6 : 5);
            FIELD(int32_t, self, 0xa4) = 0;
        }
        int32_t c2 = FIELD(int32_t, self, 0x9c);
        FIELD(int32_t, self, 0xa0) = c2;
        uint32_t newval = (uint32_t)c2 - (uint32_t)param;
        FIELD(uint32_t, self, 0x9c) = newval;
        return newval;
    }
    return diffu;
}
