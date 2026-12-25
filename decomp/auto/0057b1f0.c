#include "../types/duel.h"

/* a targetable face up monster on the other side */
GAME_FN(0x57b1f0, CDECLCALL, uint32_t, Target_OpponentsFaceUp, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5) return 0;
    if (effect->player == player) return 0;

    Place *card_place = PLACE_OF(player, place);
    if (card_place->card.id == 0) return 0;
    if (!CALL(Place_CanBeTargeted, player, place)) return 0;

    return card_place->face_up;
}
