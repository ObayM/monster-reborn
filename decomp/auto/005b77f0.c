#include "../decomp.h"

GAME_FN(0x5b77f0, CDECLCALL, uint32_t, Cpu_SetPosition, (uint32_t p1, uint32_t p2, int32_t p3)) {
    int32_t st;
    uint32_t pl;
    uint16_t flags;

    if (p3 == 0) {
        CALL(Cpu_ForecastBattles, (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1));
        {
            uint16_t v = (uint16_t)GAME_VAR(uint32_t, 0xa579ac);
            uint32_t bit = ((uint32_t)v >> (p2 & 31)) & 1;
            st = (int32_t)(bit != 0) - 1;
        }
    } else {
        st = (int32_t)CALL(Cpu_PickPosition, p1, p2);
    }

    if (CALL(Monster_CanChangePosition, p1, p2) == 0)
        return 0;

    if (st == 0) {
        pl = GAME_VAR(uint32_t, Duel_Phase) & 1;
        flags = GAME_VAR(uint16_t, Place_Flags + p2 * 0x90 + pl * 0xd44);
        if (flags & 2) {
            if (!(flags & 1))
                return 0;
        } else {
            uint32_t r;
            if (CALL(Player_CanNormalSummon, pl) == 0)
                return 0;
            pl = GAME_VAR(uint8_t, Duel_Phase) & 1;
            r = GAME_VAR(uint16_t, Place_Card + p2 * 0x90 + pl * 0xd44) & 0xfff;
            if (CALL(Card_IsToon, r) != 0) {
                if (CALL(Player_CanSpecialSummon, (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1)) == 0)
                    return 0;
                if (CALL(Player_HasToonWorld, (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1)) == 0)
                    return 0;
            }
            CALL(Summon_Flip, (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1), p2);
            return 1;
        }
    } else if (st == 1) {
        pl = GAME_VAR(uint32_t, Duel_Phase) & 1;
        if (GAME_VAR(uint8_t, Place_Flags + p2 * 0x90 + pl * 0xd44) & 1)
            return 0;
    } else {
        return 0;
    }

    CALL(Monster_SwitchPosition, pl, p2, 0, 0, 1);
    return 1;
}
