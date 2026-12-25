#include "../decomp.h"

/* calls a callback unless either of two state checks is active */
GAME_FN(0x403bc0, CDECLCALL, uint32_t, Reaction_OnCardActivated, (uint32_t param_1, uint32_t param_2)) {
    uint32_t r = CALL(Duel_IsMode6);
    if (r != 0) {
        return r;
    }
    r = CALL(Duel_IsNetGame);
    if (r != 0) {
        return r;
    }
    return CALL_CDECL(GAME_VAR(uint32_t, ADDR(Reaction_Table)), param_1, param_2, 0);
}
