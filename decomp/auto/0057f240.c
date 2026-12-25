#include "../types/duel.h"

/* Time Wizard needs a monster of the other player on the table */
GAME_FN(0x57f240, CDECLCALL, uint32_t, CanUse_TimeWizard, (Effect *effect, uint32_t cause, uint32_t part))
{
    if (part != 0 || !PLACE_OF(effect->player, effect->place)->ready) return 0;

    for (uint32_t place = 0; place < 5; place++) {
        if (PLACE_OF(1 - effect->player, place)->card.id != 0) return 1;
    }
    return 0;
}
