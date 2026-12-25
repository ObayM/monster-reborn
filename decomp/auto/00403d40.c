#include "../decomp.h"

/* asks the reaction handler to play voice line 08, except in a net or demo game */
GAME_FN(0x403d40, CDECLCALL, void, Reaction_PlayLine08, (uint32_t arg1, uint32_t arg2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f8), arg1, arg2, 0);
}
