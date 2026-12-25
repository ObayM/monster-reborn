#include "../types/events.h"

/* Posts Solemn Wishes' value event and gains 500 life when it is active. */
GAME_FN(0x59d5f0, CDECLCALL, uint32_t, Field_RunSolemnWishes, (void)) {
    uint32_t result = 0;
    for (uint32_t side = 0; (int32_t)side < 2; side++) {
        uint32_t who = DUEL.phase.player ^ side;
        for (uint32_t i = 5; (int32_t)i < 10; i++) {
            Place *spell = PLACE_OF(who, i);
            uint32_t card = spell->card.id;
            if ((uint16_t)CALL(Card_Kind, card) == KIND_SOLEMN_WISHES && spell->value != 0) {
                CALL(Event_Post, EVENT_OF(who, EVENT_SET_VALUE), i, 0, 0);
                if (spell->face_up && !spell->negated && !spell->in_use) {
                    CALL(Event_ShowEffect, who, card, i);
                    CALL(Player_GainLife, who, 500);
                    result = 1;
                }
            }
        }
    }
    return result;
}
