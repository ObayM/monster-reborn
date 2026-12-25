#include "../types/events.h"

/* Posts Magic Thorn's effect for the opponent's spell places */
GAME_FN(0x59ce90, CDECLCALL, void, Field_CountMagicThorn, (int32_t side, uint32_t arg)) {
    uint32_t inv = 1 - (uint32_t)side;
    Place *place = PLACE_OF(inv, 5);
    for (uint32_t place_number = 5; place_number < 10; place_number++, place++) {
        if ((uint16_t)CALL(Card_Kind, place->card.id) == KIND_MAGIC_THORN &&
            place->face_up && !place->negated && !place->in_use)
            CALL(Event_Post, EVENT_OF(inv, EVENT_SET_VALUE), place_number, arg, 1);
    }
}
