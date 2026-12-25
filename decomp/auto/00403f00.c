#include "../decomp.h"

/* checks two global states and a flag byte, then calls a handler */
GAME_FN(0x403f00, CDECLCALL, void, Duel_PlayNullCue, (uint32_t param_1)) {
    if (CALL(Duel_IsMode6) == 0) {
        if (CALL(Duel_IsNetGame) == 0) {
            uint32_t flag = (~Duel_Seats) & 1;
            if (param_1 == flag) {
                CALL(Sound_Play, 0, 0);
            }
        }
    }
}
