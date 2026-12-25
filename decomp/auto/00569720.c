#include "../types/duel.h"

/* the first spell place, 5 to 10, where this player has a face up card of the kind */
GAME_FN(0x569720, CDECLCALL, int32_t, Field_FindFaceUpSpell, (uint32_t player, uint32_t kind)) {
    for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
        Place *spot = PLACE_OF(player, place);
        uint16_t id = spot->card.id;
        if (id != 0 && spot->face_up && (uint16_t)CALL(Card_Kind, id) == (uint16_t)kind) {
            return (int32_t)place;
        }
    }
    return -1;
}
