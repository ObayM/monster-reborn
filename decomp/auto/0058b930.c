#include "../types/duel.h"

/* Appropriate: draw two cards */
GAME_FN(0x58b930, CDECLCALL, uint32_t, Run_Appropriate, (Effect *effect))
{
    if (effect->negated) return 0;

    Place *place = PLACE_OF(effect->player, effect->place);
    uint32_t result = 0;

    if (place->card.id == effect->id && effect->part == 1)
        result = CALL(Player_Draw, effect->player, 2);

    return result & 0xffff0000u;
}
