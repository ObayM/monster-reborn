#include "../decomp.h"

/* checks two global states and a flag byte, then calls a handler */
GAME_FN(0x403f00, CDECLCALL, void, sub_403f00, (uint32_t param_1)) {
    if (CALL(State_Is6) == 0) {
        if (CALL(Duel_IsNetGame) == 0) {
            uint32_t flag = (~GAME_VAR(uint8_t, Duel_Seats)) & 1;
            if (param_1 == flag) {
                CALL(Sound_Play, 0, 0);
            }
        }
    }
}
