#include "../decomp.h"

/* plays a cue when a message comes from the seat the viewer isn't sitting in */
GAME_FN(0x403dd0, CDECLCALL, void, Duel_PlaySeatCue, (uint32_t seat)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    uint32_t expected = (~(uint32_t)Duel_Seats) & 1;
    if (seat == expected) {
        CALL(Sound_Play, 0x1000004e, 0);
    }
}
