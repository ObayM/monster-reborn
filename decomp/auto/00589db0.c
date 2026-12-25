#include "../types/events.h"

/* Forceful Sentry: look at the other player's hand and shuffle one of its cards into their deck */
GAME_FN(0x589db0, CDECLCALL, uint16_t, Run_ForcefulSentry, (Effect *effect)) {
    uint8_t player = effect->targets[0] & 1;

    if (effect->negated) {
        return 0;
    }

    uint8_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint16_t index = Question_Result;
        Card *card = (Card *)CALL(Card_At, player, PLACE_HAND, index);
        uint32_t word = card->word;

        CALL(Hand_ToDeck, player, index, 1);
        CALL(Event_Post, EVENT_OF(word >> 12 & 1, EVENT_SHUFFLE_DECK), 1, 0, 0);
        return 100;
    }

    if (step != 0x80) {
        return 0;
    }

    uint8_t asked = effect->player;
    if (player == asked) {
        CALL(Question_HandCard, asked, effect->id);
    } else {
        CALL(Question_OpponentsHandCard, asked);
    }
    return 0x7f;
}
