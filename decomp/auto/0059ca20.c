#include "../types/events.h"

GAME_FN(0x59ca20, CDECLCALL, void, Field_RunCastleOfDarkIllusions, (uint32_t player)) {
    if ((int32_t)CALL(Field_CountFaceUpBoth, KIND_CASTLE_OF_DARK_ILLUSIONS) <= 0) return;
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t i = 0; i < 5; i++) {
            uint16_t id = (uint16_t)CALL(Card_FromKind, KIND_PUMPKING_THE_KING_OF_GHOSTS);
            Place *place = PLACE_OF(side, i);
            if (place->card.id != id || !place->face_up) continue;
            if (place->ready) {
                CALL(Event_ShowEffect, side, place->card.id, i);
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_EFFECT_READY), i, 0, 0);
            }
            if (side == player && place->turns < 4) {
                CALL(Event_ShowEffect, side, place->card.id, i);
                CALL(Event_Post, EVENT_OF(side, EVENT_COUNT_TURNS), i, 1, 0);
            }
        }
    }
}
