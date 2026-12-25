#include "../types/events.h"

GAME_FN(0x59da10, CDECLCALL, void, Field_CountRapidFireMagician, (uint32_t player)) {
    for (uint32_t slot = 0; slot < 5; slot++) {
        Place *place = PLACE_OF(player, slot);
        Card card = place->card;
        if ((uint16_t)CALL(Card_Kind, card.id) == KIND_RAPID_FIRE_MAGICIAN && place->face_up) {
            if (CALL(Card_IsProhibited, card.id, Card_Serial(card.word)) == 0) {
                CALL(Event_Post, EVENT_OF(player, EVENT_SET_VALUE), slot, 1, 1);
            }
        }
    }
}
