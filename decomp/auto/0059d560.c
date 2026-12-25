#include "../types/events.h"

/* Posts Solemn Wishes' value event for each active copy. */
GAME_FN(0x59d560, CDECLCALL, void, Field_CountSolemnWishes, (uint32_t side)) {
    for (int32_t i = 5; i < 10; i++) {
        Place *spell = PLACE_OF(side, i);
        if ((uint16_t)CALL(Card_Kind, spell->card.id) == KIND_SOLEMN_WISHES) {
            if (spell->face_up && !spell->negated && !spell->in_use) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), i, 1, 1);
            }
        }
    }
}
