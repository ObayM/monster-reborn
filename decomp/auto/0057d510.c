#include "../types/duel.h"

/* The effect's card must still lie on the table, face up. */
GAME_FN(0x57d510, CDECLCALL, int32_t, Cost_MutantMindmaster, (Effect *effect)) {
    Place *place = PLACE_OF(effect->player, effect->place);
    if (place->card.id == 0) return -1;
    return place->face_up ? 1 : -1;
}
