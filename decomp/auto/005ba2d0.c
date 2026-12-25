#include "../types/duel.h"

/* whether a chain link belongs to the player away from this screen, once the duel runs over the net */
GAME_FN(0x5ba2d0, CDECLCALL, uint32_t, Chain_IsTheirs, (Effect *effect)) {
    if (!DUEL.phase.over_net)
        return 0;
    return (effect->by_other ^ effect->player ^ SEATS.viewer) & 1;
}
