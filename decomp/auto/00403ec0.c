#include "../types/duel.h"

/* outside mode 6 and net games, play the turn cue for the player who is not on this screen */
GAME_FN(0x403ec0, CDECLCALL, void, Duel_PlayTurnCue, (uint32_t player)) {
    if (CALL(Duel_IsMode6) == 0 && CALL(Duel_IsNetGame) == 0 && player == (uint32_t)!SEATS.viewer) {
        CALL(Sound_Play, 0x10000042, 0);
    }
}
