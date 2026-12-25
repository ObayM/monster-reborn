#include "../types/events.h"

/* In the standby phase, goes over the set spell and trap cards and asks whether the one that may be
 * used now should be turned up */
GAME_FN(0x5a7550, CDECLCALL, uint32_t, Standby_Inspection, (uint32_t player)) {
    uint32_t opponent = 1u - player;
    uint32_t list_state = Duel_ListState;
    uint32_t place = (list_state >> 8) & 0x7f;

    if (place != 0) {
        /* coming back after the question was answered */
        if (Question_Result == 0)
            return 1;

        Card *card = &PLACE_OF(opponent, place)->card;
        uint32_t id = card->id;

        CALL(Event_Post, EVENT_OF(opponent, EVENT_USE_SET_CARD), place, 0, 0);

        CALL(Effect_QueueAlways,
             ((place & 0x1f) | (opponent << 15) | 0x20) << 16 | id, Card_Serial(card->word));
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x80ff;
        return 0;
    }

    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)((list_state & 0x85ff) | 0x0500);

    for (;;) {
        list_state = Duel_ListState;
        if ((list_state & 0x7f00) >= 0xa00)
            return 1;

        place = (list_state >> 8) & 0x7f;
        uint32_t id = PLACE_OF(opponent, place)->card.id;

        if ((uint16_t)CALL(Card_Kind, id) == 0x489 &&
            CALL(Place_CanUseFaceUp, opponent, place, id) != 0) {
            CALL(Question_YesNo, opponent, 0x489);
            return 0;
        }

        list_state = Duel_ListState;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^=
            (uint16_t)((((list_state & 0xff00) + 0x100) ^ list_state) & 0x7f00);
    }
}
