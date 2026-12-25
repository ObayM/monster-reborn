#include "../decomp.h"

/* dispatches (param_1, param_2, 0) through a global callback if both state checks fail */
GAME_FN(0x403bf0, CDECLCALL, uint32_t, Reaction_OnCardPlayed, (uint32_t param_1, uint32_t param_2)) {
    uint32_t r = CALL(Duel_IsMode6);
    if (r != 0) return r;
    r = CALL(Duel_IsNetGame);
    if (r != 0) return r;
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3dc), param_1, param_2, 0);
}
