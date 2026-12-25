#include "../types/events.h"

/* Picks a random card of a player's hand, shows it, and banishes it or records which one it was */
GAME_FN(0x5a93c0, CDECLCALL, uint32_t, Ask_RandomHandCard, (uint32_t player, uint32_t how, uint32_t count)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return 1;

    if (DUEL.question.step != 0) {
        if ((Discard_Left & 0xff) == 0)
            return 1;

        int32_t pick = (int32_t)CALL(Rand_Range, self->hand_count);
        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_RANDOM_PICK), 0, 0, 0);
        CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player, (pick & 0xff) << 8 | PLACE_HAND, 0);

        if (count == 0) {
            DUEL.question.results[0] = (uint16_t)pick;
            return 1;
        }
        CALL(Card_Banish, player, &self->hand[pick], how != 0);

        uint32_t left = Discard_Left;
        Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
        return 0;
    }

    uint32_t left = Discard_Left;
    uint16_t state = DUEL.question.state;
    Discard_Left = left ^ (((count != 0 ? count : 1) ^ left) & 0xff);
    DUEL.question.state = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
    return 0;
}
