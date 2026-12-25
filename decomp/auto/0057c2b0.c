#include "../types/duel.h"

/* Targets a monster that was special summoned */
GAME_FN(0x57c2b0, CDECLCALL, uint32_t, Target_VanitysFiend, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;

    if (place >= 5) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    return spot->special_summoned;
}
