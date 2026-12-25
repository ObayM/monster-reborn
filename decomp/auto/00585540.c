#include "../cards.h"
#include "../types/cursor.h"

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
GAME_FN(0x585540, CDECLCALL, uint16_t, Run_ClawOfHermos, (EventSlot *slot))
{
    if (slot->flags & 4)
        return 0;

    uint32_t step = Ask_RunStep;

    if (step == 0x7f) {   /* the toss has been made */
        uint32_t coin = CALL(Rand_Range, 2);
        uint16_t at = slot->at;
        uint16_t guess = Dialog_Answer;
        uint32_t event = (((coin & 0xffff0000u) | at) << 15) | EVENT_TOSS_COIN;
        CALL(Event_Post, event, guess, coin, (at >> 1) & 0x1f);

        /* the slot and the answer are read again: Event_Post may have changed them */
        uint16_t at_now = slot->at;
        uint16_t answer = Dialog_Answer;
        uint16_t card = slot->card;
        uint32_t guessed_right = (coin == answer);
        CALL(Event_AddLink, at_now & 1, card, TABLE_SPOT(at_now & 1, (at_now >> 1) & 0x1f), (guessed_right << 8) | 0xc);
        return 10;
    }

    if (step == 0x80) {   /* ask the player, or let the computer toss */
        if (COMPUTER(slot->at & 1)) {
            Dialog_Answer = (uint16_t)CALL(Rand_Range, 2);
            return 0x7f;
        }
        CALL(Dialog_SetText, STR(0x38, "Coin-toss Selection:"));
        CALL(Dialog_SetKind, DIALOG_COIN, 0);
        return 0x7f;
    }

    uint32_t offset = step - 0x80;
    uint16_t at = slot->at;
    uint32_t event = (((offset & 0xffff0000u) | at) << 15) | EVENT_SET_EFFECT_READY;
    CALL(Event_Post, event, (at >> 1) & 0x1f, 0, 0);
    return 0;
}
