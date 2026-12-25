#include "../cards.h"

typedef struct EventSlot EventSlot;
struct EventSlot {
    uint16_t card;    /* 0x00  the card the event is about */
    uint16_t at;      /* 0x02  bit 0 the player, bits 1 to 5 the place */
    uint8_t flags;    /* 0x04 */
};
_Static_assert(offsetof(EventSlot, card) == 0 &&
               offsetof(EventSlot, at) == 2 &&
               offsetof(EventSlot, flags) == 4, "EventSlot");

/* a coin toss */
GAME_FN(0x585540, CDECLCALL, uint16_t, Run_ClawOfHermos, (EventSlot *slot)) {
    uint32_t step;
    uint32_t coin;
    uint16_t place;
    uint16_t answer;
    uint32_t at_byte;
    uint32_t event;
    uint32_t where;
    uint16_t place_again;
    uint16_t answer_again;
    uint16_t card;
    uint32_t matched;

    if ((slot->flags & 4u) != 0u) {
        return 0u;
    }

    step = (uint32_t)Ask_RunStep;

    if (step == 0x7fu) {   /* the toss has been made */
        coin = CALL(Rand_Range, 2);
        place = slot->at;
        answer = Dialog_Answer;
        event = (((coin & 0xffff0000u) | (uint32_t)place) << 15) | 0xe0u;
        where = ((uint32_t)(uint8_t)place >> 1) & 0x1fu;
        CALL(Event_Post, event, (uint32_t)answer, coin, where);

        /* the slot and the answer are read again: Event_Post may have changed them */
        place_again = slot->at;
        answer_again = Dialog_Answer;
        card = slot->card;
        at_byte = (uint32_t)(uint8_t)place_again;
        matched = (coin == (uint32_t)answer_again) ? 1u : 0u;

        CALL(Event_AddLink,
                   (uint32_t)place_again & 1u,
                   (uint32_t)card,
                   (((at_byte >> 1) & 0x1fu) << 8) | (at_byte & 1u),
                   (matched << 8) | 0xcu);
        return 10u;
    }

    if (step == 0x80u) {   /* ask the player, or let the computer toss */
        if (COMPUTER(slot->at & 1)) {
            coin = CALL(Rand_Range, 2);
            Dialog_Answer = (uint16_t)coin;
            return 0x7fu;
        }
        CALL(Dialog_SetText, 0x38);   /* "Coin-toss Selection:" */
        CALL(Dialog_SetKind, 7, 0);
        return 0x7fu;
    }

    {
        uint32_t offset = step - 0x80u;
        place = slot->at;
        at_byte = (uint32_t)(uint8_t)place;
        event = (((offset & 0xffff0000u) | (uint32_t)place) << 15) | 0x94u;
        where = (at_byte >> 1) & 0x1fu;
        CALL(Event_Post, event, where, 0, 0);
        return 0u;
    }
}
