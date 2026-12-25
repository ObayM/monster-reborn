#include "../decomp.h"

/* tells the reaction handler life points were lost, except in a net or demo game */
GAME_FN(0x403ce0, CDECLCALL, void, Reaction_OnLifeLoss, (uint32_t arg1, uint32_t arg2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f0), arg1, 0, arg2);
}
