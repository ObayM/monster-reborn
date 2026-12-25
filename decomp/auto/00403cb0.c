#include "../decomp.h"

/* tells the reaction handler a summon happened, except in a net or demo game */
GAME_FN(0x403cb0, CDECLCALL, uint32_t, Reaction_OnSummon, (uint32_t arg1, uint32_t arg2)) {
    uint32_t mode = CALL(Duel_IsMode6);
    if (mode != 0) {
        return mode;
    }
    uint32_t net = CALL(Duel_IsNetGame);
    if (net != 0) {
        return net;
    }
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3ec), arg1, arg2, 0);
}
