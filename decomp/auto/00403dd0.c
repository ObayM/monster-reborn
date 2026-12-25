#include "../decomp.h"

/* triggers a message when two state checks both return zero and the flag matches the complement of a global byte */
GAME_FN(0x403dd0, CDECLCALL, void, Duel_PlaySeatCue, (uint32_t param_1)) {
    if (CALL(Duel_IsMode6) == 0) {
        if (CALL(Duel_IsNetGame) == 0) {
            uint32_t expected = (~(uint32_t)Duel_Seats) & 1;
            if (param_1 == expected) {
                CALL(Sound_Play, 0x1000004e, 0);
            }
        }
    }
}
