#include "../decomp.h"

/* calls the function pointer at 0x5da3e4 with (a, b, 0) unless game state checks are nonzero */
GAME_FN(0x403c50, CDECLCALL, void, Reaction_OnTurn, (uint32_t a, uint32_t b)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e4), a, b, 0);
}
