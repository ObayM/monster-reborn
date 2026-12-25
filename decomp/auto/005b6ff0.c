#include "../decomp.h"

/* Handles a played card/effect: picks target slots via helpers, then commits the action */
GAME_FN(0x5b6ff0, CDECLCALL, uint32_t, sub_5b6ff0, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t a = p1 & 1;
    uint32_t v = FIELD(uint16_t, (void *)Player_Hand, (p2 + a * 849) * 4) & 0xfff;
    uint32_t r, A, B, idx, val, t, u;

    if (CALL(Player_CanNormalSummon, p1) == 0) {
        p3 = 1;
    }
    r = CALL(Card_Level, v) & 0xffff;
    if (r == 0) {
        return 1;
    }
    if (r <= 4) {
        idx = CALL(Field_FindFreeZone, p1);
        CALL(sub_5ad740, p1, p2, idx, 0, (uint32_t)(p3 == 0));
        CALL(Player_SetFlagBit_579930, p1, 0x11, 1);
        return 1;
    }
    if (r <= 6) {
        uint32_t lo, hi;
        A = CALL(sub_5aece0, p1, 0xffffffff, v, 0);
        if (A == 0xffffffff) return 1;
        lo = A & 0xff;
        hi = (A >> 8) & 0xff;
        if (lo == p1) {
            if (CALL(CardEvaluate_5b6e40, hi) != 0) {
                CALL(sub_5ad960, p1, hi);
                return 0;
            }
            if (CALL(Zone_IsUsable, p1, hi) != 0) {
                idx = hi;
            } else {
                idx = CALL(Field_FindFreeZone, p1);
            }
        } else {
            idx = CALL(Field_FindFreeZone, p1);
        }
        if ((int32_t)idx < 0) return 1;
        val = (hi | (lo << 4)) | 0x80;
        CALL(sub_5ad740, p1, p2, idx, val, (uint32_t)(p3 == 0));
        CALL(Player_SetFlagBit_579930, p1, 0x11, 1);
        return 1;
    }

    A = CALL(sub_5aece0, p1, 0xffffffff, v, 0);
    B = CALL(sub_5aece0, p1, A, v, 0);
    if (A == 0xffffffff) return 1;
    if (B == 0xffffffff) return 1;
    {
        uint32_t aLo = A & 0xff, aHi = (A >> 8) & 0xff;
        uint32_t bLo = B & 0xff, bHi = (B >> 8) & 0xff;
        int done = 0;
        idx = aLo;
        if (p1 == aLo) {
            if (CALL(CardEvaluate_5b6e40, aHi) != 0) {
                CALL(sub_5ad960, aLo, aHi);
                return 0;
            }
        }
        if (p1 == bLo) {
            if (CALL(CardEvaluate_5b6e40, bHi) != 0) {
                CALL(sub_5ad960, bLo, bHi);
                return 0;
            }
        }
        if (aLo == p1) {
            idx = aHi;
            if (CALL(Zone_IsUsable, p1, idx) != 0) done = 1;
        }
        if (!done) {
            if (bLo == p1) {
                idx = bHi;
                if (CALL(Zone_IsUsable, p1, idx) != 0) done = 1;
            }
            if (!done) {
                idx = CALL(Field_FindFreeZone, p1);
            }
        }
        if ((int32_t)idx < 0) return 1;
        t = (uint8_t)(((uint8_t)(bLo | 0xf8) << 4) | bHi);
        u = (uint8_t)((uint8_t)(aLo | 0xf8) << 4);
        val = (t << 8) | u | aHi;
        CALL(sub_5ad740, p1, p2, idx, val, (uint32_t)(p3 == 0));
        CALL(Player_SetFlagBit_579930, p1, 0x11, 1);
    }
    return 1;
}
