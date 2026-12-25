#include "../types/events.h"

/* Runs Magic Thorn's damage for each face-up Magic Thorn */
GAME_FN(0x59cf30, CDECLCALL, uint32_t, Field_RunMagicThorn, (void)) {
    uint32_t result = 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t side = n ^ DUEL.phase.player;
        Place *place = PLACE_OF(side, 5);
        for (uint32_t place_number = 5; place_number < 10; place_number++, place++) {
            uint32_t card_id = place->card.id;
            uint16_t kind = (uint16_t)CALL(Card_Kind, card_id);
            if (kind == KIND_MAGIC_THORN && place->value != 0) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), place_number, 0, 0);
                if (place->face_up && !place->negated && !place->in_use) {
                    CALL(Event_ShowEffect, side, card_id, place_number);
                    CALL(Player_TakeDamage, 1 - side, (uint32_t)place->value * 500);
                    result = 1;
                }
            }
        }
    }
    return result;
}
