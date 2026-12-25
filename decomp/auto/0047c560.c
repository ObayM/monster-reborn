#include "../decomp.h"

/* per-tick update of a counter-style value: steps the displayed value at +0x28 toward 0 by 100/10/1 and adds to +0x24 */
GAME_FN(0x47c560, THISCALL, void, LifeDisplay_Update, (uint8_t *self)) {
    int32_t cur = FIELD(int32_t, self, 0x28);
    int32_t neg = cur < 0;
    int32_t absv;
    int32_t amt;
    int32_t t;
    int32_t v;

    FIELD(int32_t, self, 0x38) = ((FIELD(int32_t, self, 0x3c) != 0) + FIELD(int32_t, self, 0x38) + 1) & 0x7f;

    absv = neg ? (int32_t)(0u - (uint32_t)cur) : cur;

    if (FIELD(int32_t, self, 0x34) < 0x100) {
        FIELD(int32_t, self, 0x34) = FIELD(int32_t, self, 0x34) + 8;
    } else if (FIELD(uint8_t, self, 0x30) == 0) {
        if (absv >= 100) {
            absv -= 100;
            amt = neg ? -100 : 100;
            FIELD(int32_t, self, 0x24) = FIELD(int32_t, self, 0x24) + amt;
            CALL(Player_ChangeLife, FIELD(uint32_t, self, 0x20), (uint32_t)amt);
        } else if (absv >= 10) {
            absv -= 10;
            amt = neg ? -10 : 10;
            FIELD(int32_t, self, 0x24) = FIELD(int32_t, self, 0x24) + amt;
            CALL(Player_ChangeLife, FIELD(uint32_t, self, 0x20), (uint32_t)amt);
        } else if (absv >= 1) {
            absv -= 1;
            amt = neg ? -1 : 1;
            FIELD(int32_t, self, 0x24) = FIELD(int32_t, self, 0x24) + amt;
            CALL(Player_ChangeLife, FIELD(uint32_t, self, 0x20), (uint32_t)amt);
        }
    }

    cur = FIELD(int32_t, self, 0x28);
    t = cur < 0 ? (int32_t)(0u - (uint32_t)cur) : cur;
    if (absv != t) {
        FIELD(int32_t, self, 0x3c) = 0x1f;
    }
    if (neg) {
        absv = (int32_t)(0u - (uint32_t)absv);
    }
    v = FIELD(int32_t, self, 0x24);
    FIELD(int32_t, self, 0x28) = absv;
    if (v < 0) v = 0;
    FIELD(int32_t, self, 0x24) = v;
    if (v > 0xffff) v = 0xffff;
    FIELD(int32_t, self, 0x24) = v;

    t = FIELD(int32_t, self, 0x3c);
    FIELD(int32_t, self, 0x3c) = t - (t > 0);
}
