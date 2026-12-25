#include "../types/duel.h"

/* Mystical Space Typhoon and Dust Tornado on cards set this turn, in the end phase */
GAME_FN(0x5b1f10, CDECLCALL, uint32_t, Cpu_WantsToHitNewCards, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_END) return 0;
    uint32_t player = effect->player ^ 1;
    for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id != 0 && !spot->may_use) return 1;
    }
    return 0;
}
