#include "../decomp.h"

/* state machine step: advances the phase at +0x10 and counter at +0x14, and at phase 7 fires effects for both sides */
GAME_FN(0x414110, THISCALL, void, AttackDisplay_Update, (uint8_t *self)) {
    int32_t state = FIELD(int32_t, self, 0x10);
    switch (state) {
    case 3:
        if (FIELD(int32_t, self, 0x14) >= 0x80) return;
        FIELD(int32_t, self, 0x14) = FIELD(int32_t, self, 0x14) + 0x10;
        return;
    case 4: {
        int32_t v = FIELD(int32_t, self, 0x14) + 0x10;
        FIELD(int32_t, self, 0x14) = v;
        if (v < 0x200) return;
        FIELD(int32_t, self, 0x10) = state + 1;
        return;
    }
    case 6: {
        int32_t v = FIELD(int32_t, self, 0x14) + 0x10;
        FIELD(int32_t, self, 0x14) = v;
        if (v != 0x200) return;
        FIELD(int32_t, self, 0x14) = 0;
        FIELD(int32_t, self, 0x10) = state + 1;
        return;
    }
    case 7: {
        if (FIELD(int32_t, self, 0x14) == 0) {
            uint8_t flag = 0;
            if (FIELD(int32_t, self, 0x24) != -1) {
                uint32_t f = FIELD(uint32_t, self, 0x30 + (uint32_t)(FIELD(int32_t, self, 0x18) == 0) * 4);
                if ((f & 2) != 0 || (uint8_t)(f & 0x1c) == 4) {
                    uint8_t *r = (uint8_t *)CALL(CardViews_Get, FIELD(uint32_t, self, 0x20), 0, FIELD(uint32_t, self, 0x24));
                    if (r) {
                        FIELD(uint32_t, r, 0x18) = 2;
                        FIELD(uint32_t, r, 0x1c) = 0x100;
                    }
                    flag = 1;
                }
            }
            {
                int32_t side = FIELD(int32_t, self, 0x18);
                uint32_t f = FIELD(uint32_t, self, 0x30 + side * 4);
                if ((f & 2) != 0 || (uint8_t)(f & 0x1c) == 4) {
                    uint8_t *r = (uint8_t *)CALL(CardViews_Get, (uint32_t)side, 0, FIELD(uint32_t, self, 0x1c));
                    if (r) {
                        FIELD(uint32_t, r, 0x18) = 2;
                        FIELD(uint32_t, r, 0x1c) = 0x100;
                    }
                    flag = 1;
                }
            }
            for (int32_t i = 0; i < 2; i++) {
                int32_t amt = FIELD(int32_t, self, 0x28 + i * 4);
                if (amt != 0) {
                    uint32_t side = FIELD(uint32_t, self, 0x18);
                    uint32_t a = side;
                    uint32_t b;
                    if ((uint32_t)i != side) a = FIELD(uint32_t, self, 0x20);
                    if ((uint32_t)i == side) b = FIELD(uint32_t, self, 0x1c);
                    else b = FIELD(uint32_t, self, 0x24);
                    if (FIELD(int32_t, self, 0x24) == -1) b = 0xffffffff;
                    uint32_t f = FIELD(uint32_t, self, 0x30 + i * 4);
                    if (f & 8) {
                        a ^= 1;
                        b = 0xffffffff;
                    }
                    if (f & 0x10) b = 0xffffffff;
                    CALL(LifeDisplay_Change, (a << 6) + (uint32_t)DuelField_Instance + 0xe68, (uint32_t)(-amt), b, 1);
                    flag = 0;
                }
            }
            if (flag) {
                CALL(Sound_Play, 0x10000009, 0);
            }
        }
        {
            int32_t v = FIELD(int32_t, self, 0x14) + 8;
            FIELD(int32_t, self, 0x14) = v;
            if (v == 0x100) {
                int32_t s = FIELD(int32_t, self, 0x10);
                FIELD(int32_t, self, 0x14) = 0;
                FIELD(int32_t, self, 0x10) = s + 1;
            }
        }
        return;
    }
    default:
        return;
    }
}
