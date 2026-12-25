#include "../decomp.h"

/* forwards the result of a card question to the reaction handler, except in a net or demo game */
GAME_FN(0x403c20, CDECLCALL, void, Reaction_OnCardResult, (uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e0), arg1, arg2, arg3);
}
