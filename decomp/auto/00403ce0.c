#include "../decomp.h"

/* calls function pointer at 0x5da3f0 with (arg1, 0, arg2) unless one of two state checks is set */
GAME_FN(0x403ce0, CDECLCALL, void, Reaction_OnLifeLoss, (uint32_t a, uint32_t b)) {
    if (CALL(Duel_IsMode6)) {
        return;
    }
    if (CALL(Duel_IsNetGame)) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f0), a, 0, b);
}
