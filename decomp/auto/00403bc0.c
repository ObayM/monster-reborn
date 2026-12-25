#include "../decomp.h"

/* hands a card activation to the reaction callback, unless the duel is mode 6 or over the net */
GAME_FN(0x403bc0, CDECLCALL, uint32_t, Reaction_OnCardActivated, (uint32_t arg1, uint32_t arg2)) {
    uint32_t skip = CALL(Duel_IsMode6);
    if (skip != 0) return skip;
    skip = CALL(Duel_IsNetGame);
    if (skip != 0) return skip;
    return CALL_CDECL(GAME_VAR(uint32_t, ADDR(Reaction_Table)), arg1, arg2, 0);
}
