#include "../types/duel.h"

/* face-down cards on this side that may be turned up now, of one kind or all */
GAME_FN(0x56a960, CDECLCALL, int32_t, Field_CountSetReadyIn, (uint32_t unused, uint32_t side, int32_t want)) {
    uint16_t wanted = (uint16_t)want;
    int32_t count = 0;
    for (uint32_t place = 0; place < 11; place++) {
        Place *spot = PLACE_OF(side, place);
        if (spot->card.id == 0 || spot->face_up || spot->negated || !spot->may_use)
            continue;
        if (wanted == 0 || (uint16_t)CALL(Card_Kind, spot->card.id) == wanted)
            count++;
    }
    return count;
}
