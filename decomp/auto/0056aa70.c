#include "../types/duel.h"

/* Counts the face up monsters of the same name in both players' monster zones, the other player's side first */
GAME_FN(0x56aa70, CDECLCALL, int32_t, Field_CountSameName, (uint32_t player, uint32_t place)) {
    Place *here = PLACE_OF(player, place);
    if (!here->face_up || here->card.id == 0) return 0;
    uint32_t id = here->card.id;

    int32_t count = 0;
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t owner = side == 0 ? 1 - player : player;
        for (uint32_t pos = 0; pos < 5; pos++) {
            if (side != 0 && pos == place) continue;    /* don't count the card itself */
            Place *spot = PLACE_OF(owner, pos);
            if (spot->card.id != 0 && spot->face_up && CALL(Card_SameName, spot->card.id, id) != 0)
                count++;
        }
    }
    return count;
}
