#include "../decomp.h"

GAME_FN(0x5bc620, THISCALL, uint32_t, Duel_RunTurn, (uint32_t this_val)) {
    uint8_t cl = GAME_VAR(uint8_t, Duel_Phase);
    uint32_t bVar1 = cl & 1u;
    uint32_t v = GAME_VAR(uint32_t, Duel_Seats);

    if ((v & 0x180u) == 0x80u) {
        return (v >> 9) & 1u;
    }

    if (((cl & 0x10u) != 0 &&
         (GAME_VAR(uint8_t, Pending_Questions) & 0x20u) != 0) ||
        (GAME_VAR(uint8_t, Duel_Terrain) & 0x10u) != 0) {
        return 1;
    }

    if (CALL(Dialog_Run) != 0) return 0;
    if (CALL(Question_Run) != 0) return 0;
    if (CALL(Summon_Run) != 0) return 0;
    if (CALL(Menu_Run) != 0) return 0;
    if (CALL(Chain_Run) != 0) return 0;
    if (CALL(Field_Settle) != 0) return 0;
    if (CALL(Duel_CheckWin) != 0) return 1;

    v = GAME_VAR(uint32_t, Duel_Seats);

    uint32_t shifted = ((((v & 0xffu) >> 1) & 3u) >> (bVar1 & 31u));

    if ((shifted & 1u) != 0) {
        CALL(Cpu_RunTurn);
        return 0;
    }

    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x10u) != 0) {
        uint32_t inverted = (~v) & 1u;
        if (bVar1 == inverted) {
            CALL_CDECL(AT_Pending_Run);
            return 0;
        }
    }

    CALL(Player_RunTurn);
    return 0;
}
