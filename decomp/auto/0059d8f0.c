#include "../types/events.h"

GAME_FN(0x59d8f0, CDECLCALL, uint32_t, Field_RunCardOfSafeReturn, (void)) {
    uint32_t result = 0;
    for (uint32_t loop = 0; loop < 2; loop++) {
        uint32_t side = DUEL.phase.player ^ loop;
        for (uint32_t slot = 5; slot < 10; slot++) {
            Place *place = PLACE_OF(side, slot);
            uint32_t card_id = place->card.id;
            if ((uint16_t)CALL(Card_Kind, card_id) == KIND_CARD_OF_SAFE_RETURN && place->value != 0) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), slot, 0, 0);
                if (place->face_up && !place->negated && !place->in_use) {
                    uint32_t serial = Card_Serial(place->card.word);
                    uint32_t queued = (((slot & 0x1f) | (side << 15) | 0xa20) << 16) | card_id;
                    CALL(Effect_Queue, queued, serial, 0);
                    result = 1;
                }
            }
        }
    }
    return result;
}
