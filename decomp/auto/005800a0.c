#include "../types/duel.h"

/* Any use but the effect that comes by itself needs a card in its place */
GAME_FN(0x5800a0, CDECLCALL, uint32_t, CanUse_ParasiteParacide, (Effect *effect)) {
    if (effect->part != 2) {
        Place *place = PLACE_OF(effect->player, effect->place);
        if (place->card.id == 0)
            return 0;
    }
    return 1;
}
