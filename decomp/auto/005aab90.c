#include "../decomp.h"

/* 1 may be summoned, 0x10 may be set */
GAME_FN(0x5aab90, CDECLCALL, uint32_t, Summon_CheckNormal, (uint32_t p1, uint32_t p2)) {
    uint32_t local_4 = 0;
    uint32_t a = 1;
    uint32_t b = 0x10;
    uint32_t idx;

    if ((uint16_t)p2 == 0) return 0;
    if (CALL(Card_IsMonster, p2) == 0) return 0;
    idx = p2 & 0xffff;
    if (CALL(Card_IsProhibited, idx, 0xffffffff) != 0) {
        if (p1 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
            CALL(Hint_Set, 0x10);
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, p1, idx) == 0) {
        if (p1 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
            CALL(Hint_Set, 0x17);
        return 0;
    }
    if (CALL(Card_IsSpecialSummonOnly, p2) != 0) return 0;
    if (CALL(Player_CanNormalSummon, p1) == 0) {
        if (CALL(Field_CountActiveBoth, 0x47f) != 0) b = 0;
        a = 0;
        if (p1 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
            CALL(Hint_Set, 0x11);
    }
    if ((uint16_t)CALL(Card_Kind, p2) == 0x4e2) {
        if (GAME_VAR(uint8_t, ADDR(Player_HandCount) + (p1 & 1) * 0xd44) == 1) {
            if (CALL(Field_CountFreeZones, p1) != 0) local_4 = a;
        }
    }
    {
        uint32_t t = CALL(Card_Level, p2) & 0xffff;
        if (t <= 4) {
            if (CALL(Field_CountFreeZones, p1) == 0) {
                if (p1 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
                    CALL(Hint_Set, 0xb);
                return local_4;
            }
        } else {
            int32_t n = (int32_t)CALL(Field_CountTributesForSummon, p1, 0xffffffff);
            int32_t lim = (t <= 6) ? 1 : 2;
            if (n < lim) {
                if (p1 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
                    CALL(Hint_Set, 0);
                return local_4;
            }
            if (CALL(Summon_HasRoom, p1, 0) == 0) {
                if (p1 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
                    CALL(Hint_Set, 0xb);
                return local_4;
            }
        }
    }
    return local_4 | (b | a);
}
