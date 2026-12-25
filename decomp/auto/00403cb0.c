#include "../decomp.h"

/* if neither of two state checks is active, forwards (a, b, 0) to the callback stored at 0x5da3ec */
GAME_FN(0x403cb0, CDECLCALL, uint32_t, Reaction_OnSummon, (uint32_t param_1, uint32_t param_2)) {
    uint32_t r;

    r = CALL(Duel_IsMode6);
    if (r != 0) {
        return r;
    }
    r = CALL(Duel_IsNetGame);
    if (r != 0) {
        return r;
    }
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3ec), param_1, param_2, 0);
}
