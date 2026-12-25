#include "../types/events.h"

GAME_FN(0x59d240, CDECLCALL, void, Field_RunForcedRequisition, (uint32_t player)) {
    if (!CALL(Field_CountActive, player, KIND_FORCED_REQUISITION)) return;
    for (int32_t slot = 5; slot <= 10; slot++) {
        Place *place = PLACE_OF(player, slot);
        Card card = place->card;
        uint32_t id = card.id;
        uint32_t kind = CALL(Card_Kind, id);
        if ((uint16_t)kind != KIND_FORCED_REQUISITION) continue;
        if (!place->face_up || place->negated || place->in_use) continue;
        uint32_t event = EVENT_OF(player, EVENT_SET_VALUE);
        if (!place->requisitioned) {
            CALL(Place_ChangeFlag, player, slot, PLACE_FLAG_REQUISITIONED, 1);
            CALL(Event_Post, event, slot, 0, 0);
            uint32_t card_word = place->card.word;
            uint32_t effect_word = (((slot & 0x1f) | (player << 15) | 0x3c20) << 16) | id;
            CALL(Effect_Queue, effect_word, Card_Serial(card_word), player & 0xff);
        } else {
            CALL(Event_Post, event, slot, 1, 1);
        }
    }
}
