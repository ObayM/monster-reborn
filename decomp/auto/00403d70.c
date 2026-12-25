#include "../decomp.h"

/* plays a cue for a packet of the expected or unexpected size arriving from the other seat */
GAME_FN(0x403d70, CDECLCALL, void, Duel_PlaySizeCue, (uint32_t seat, int32_t size)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    uint32_t expected = (~Duel_Seats) & 1;
    if (seat == expected) {
        if (size == 0x40) {
            CALL(Sound_Play, 0x10000031, 0);
            return;
        }
    } else if (size == 0x80) {
        CALL(Sound_Play, 0x10000056, 0);
    }
}
