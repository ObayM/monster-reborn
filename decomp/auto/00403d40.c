#include "../decomp.h"

/* runs a callback with (a, b, 0) unless one of two global state checks is active */
GAME_FN(0x403d40, CDECLCALL, void, Reaction_PlayLine08, (uint32_t a, uint32_t b)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f8), a, b, 0);
}
