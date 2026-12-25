#include "../decomp.h"

/* calls the function pointer at 0x5da3e0 with three args unless either state check returns nonzero */
GAME_FN(0x403c20, CDECLCALL, void, Reaction_OnCardResult, (uint32_t a, uint32_t b, uint32_t c)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e0), a, b, c);
}
