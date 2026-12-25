#include "../types/duel.h"

GAME_FN(0x580050, CDECLCALL, uint32_t, CanUse_OncePerTurn, (Effect *effect, uint32_t cause, uint32_t part)) {
    Place *place;

    (void)cause;

    if (part != 0)
        return 0;

    place = PLACE_OF(effect->player, effect->place);
    return place->ready;
}
