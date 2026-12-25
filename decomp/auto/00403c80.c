#include "../decomp.h"

/* dispatches to a function pointer only when both state checks report idle */
GAME_FN(0x403c80, CDECLCALL, uint32_t, Reaction_OnCardChanged, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t r = CALL(Duel_IsMode6);
    if (r == 0) {
        r = CALL(Duel_IsNetGame);
        if (r == 0) {
            r = CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e8), a, b, c);
        }
    }
    return r;
}
