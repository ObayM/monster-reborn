#include "../types/duel.h"

/* only in main phase 1, and only if this player hasn't done anything yet this turn */
GAME_FN(0x582400, CDECLCALL, uint32_t, CanUse_ColdWave, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_MAIN1)
        return 0;

    Place *self = PLACE_OF(effect->player, PLACE_ITSELF);
    return (~self->state >> PLAYER_FLAG_HAS_ACTED) & 1;
}
