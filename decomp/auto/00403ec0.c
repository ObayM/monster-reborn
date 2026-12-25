#include "../decomp.h"

/* if not in state 6 and Duel_IsNetGame is 0, and param equals !(flag & 1), post event 0x10000042 */
GAME_FN(0x403ec0, CDECLCALL, void, sub_403ec0, (uint32_t param_1)) {
    if (CALL(State_Is6) == 0) {
        if (CALL(Duel_IsNetGame) == 0) {
            uint8_t b = GAME_VAR(uint8_t, Duel_Seats);
            if (param_1 == (uint32_t)((uint8_t)~b & 1)) {
                CALL(Sound_Play, 0x10000042, 0);
            }
        }
    }
}
