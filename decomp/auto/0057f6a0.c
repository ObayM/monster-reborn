#include "../types/duel.h"

/* can be used when the other player has a face-down monster */
GAME_FN(0x57f6a0, CDECLCALL, uint32_t, CanUse_DarkPiercingLight, (Effect *effect)) {
    Place *place = &PLAYER_OF(effect->player ^ 1)->places[PLACE_MONSTER];
    for (uint32_t i = 0; i < 5; i++, place++) {
        if (place->card.id != 0 && !place->face_up) return 1;
    }
    return 0;
}
