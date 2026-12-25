#include "../types/duel.h"

/* a face up monster on the other side, for Fissure */
GAME_FN(0x57b180, CDECLCALL, uint32_t, Target_Fissure, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5) return 0;
    if (effect->player == player) return 0;

    Place *card_place = PLACE_OF(player, place);
    if (card_place->card.id == 0) return 0;

    return card_place->face_up;
}
