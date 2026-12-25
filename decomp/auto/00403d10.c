#include "../decomp.h"

GAME_FN(0x403d10, CDECLCALL, uint32_t, sub_403d10, (uint32_t param)) {
    uint32_t result = CALL(State_Is6);
    if (result == 0) {
        result = CALL(Duel_IsNetGame);
        if (result == 0) {
            return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f4), param, 0, 0);
        }
    }
    return result;
}
