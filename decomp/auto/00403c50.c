#include "../decomp.h"

/* tells the reaction handler the turn has passed, except in a net or demo game */
GAME_FN(0x403c50, CDECLCALL, void, Reaction_OnTurn, (uint32_t arg1, uint32_t arg2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e4), arg1, arg2, 0);
}
