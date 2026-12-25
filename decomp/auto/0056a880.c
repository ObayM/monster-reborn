#include "../types/duel.h"

/* the face-up spells among this player's spell and trap places */
GAME_FN(0x56a880, CDECLCALL, uint32_t, Field_CountFaceUpSpells, (uint32_t player)) {
    uint32_t count = 0;
    for (uint32_t place = PLACE_SPELL; place < PLACE_SPELL + 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id != 0 && spot->face_up && (uint16_t)CALL(Card_Type, spot->card.id) == TYPE_SPELL)
            count++;
    }
    return count;
}
