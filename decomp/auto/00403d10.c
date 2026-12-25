#include "../decomp.h"

/* asks the reaction handler to play voice line 02 and passes its answer on, unless in a net or demo game */
GAME_FN(0x403d10, CDECLCALL, uint32_t, Reaction_PlayLine02, (uint32_t arg1)) {
    uint32_t result = CALL(Duel_IsMode6);
    if (result == 0) {
        result = CALL(Duel_IsNetGame);
        if (result == 0) {
            return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f4), arg1, 0, 0);
        }
    }
    return result;
}
