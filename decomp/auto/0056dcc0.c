#include "../types/duel.h"

// Counts the player's face up table cards the given effect reaches.
GAME_FN(0x56dcc0, CDECLCALL, uint32_t, Field_CountAffected, (uint32_t player, uint32_t value)) {
    uint32_t count = 0;

    for (uint32_t place = 0; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id != 0 && spot->face_up) {
            if (CALL(Place_CountAffecting, player, place, value) != 0) {
                count++;
            }
        }
    }
    return count;
}
