#include "../types/events.h"

GAME_FN(0x59d790, CDECLCALL, uint32_t, Field_RunCoffinSeller, (void)) {
    uint32_t result = 0;
    for (uint32_t loop = 0; loop < 2; loop++) {
        uint32_t side = DUEL.phase.player ^ loop;
        for (uint32_t slot = 5; slot < 10; slot++) {
            Place *place = PLACE_OF(side, slot);
            uint32_t card_id = place->card.id;
            if ((uint16_t)CALL(Card_Kind, card_id) == KIND_COFFIN_SELLER && place->value != 0) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), slot, 0, 0);
                if (place->face_up && !place->negated && !place->in_use) {
                    uint32_t player = DUEL.phase.player;
                    CALL(Event_ShowEffect, side, card_id, slot);
                    uint32_t amount = (place->value >> (player * 8)) & 0xff;
                    CALL(Player_TakeDamage, player, amount * 300);
                    player ^= 1;
                    amount = (place->value >> (player * 8)) & 0xff;
                    CALL(Player_TakeDamage, player, amount * 300);
                    result = 1;
                }
            }
        }
    }
    return result;
}
