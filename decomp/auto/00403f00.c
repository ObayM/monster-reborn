#include "../types/duel.h"

/* the same check as Duel_PlayTurnCue, but the cue played is 0 */
GAME_FN(0x403f00, CDECLCALL, void, Duel_PlayNullCue, (uint32_t player)) {
    if (CALL(Duel_IsMode6) == 0 && CALL(Duel_IsNetGame) == 0 && player == (uint32_t)!SEATS.viewer) {
        CALL(Sound_Play, 0, 0);
    }
}
