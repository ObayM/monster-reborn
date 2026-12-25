#include "../types/duel.h"

/* Eye of Truth, Ceremonial Bell and Respect Play */
GAME_FN(0x56d3f0, CDECLCALL, uint32_t, Player_HandIsShown, (uint32_t player))
{
    int32_t count;
    count = (int32_t)CALL(Field_CountActive, 1 - player, KIND_THE_EYE_OF_TRUTH);
    if (count > 0) {
        return 1;
    }
    count = (int32_t)CALL(Field_CountActiveBoth, KIND_CEREMONIAL_BELL);
    if (count > 0) {
        return 1;
    }
    if (player == (Duel_Phase & 1)) {
        count = (int32_t)CALL(Field_CountActiveBoth, KIND_RESPECT_PLAY);
        if (count > 0) {
            return 1;
        }
    }
    return 0;
}
