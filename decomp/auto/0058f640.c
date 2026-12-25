#include "../types/cursor.h"
#include "../types/events.h"

/* Offers to put Parasite Paracide on top of a player's deck; the player at the screen gets asked first */
typedef struct CardAction CardAction;
struct CardAction {
    uint16_t cardId; /* 0x00 */
    uint16_t flags;  /* 0x02  which player the card is used on */
    uint8_t mode;    /* 0x04 */
};
_Static_assert(offsetof(CardAction, cardId) == 0 &&
               offsetof(CardAction, flags) == 2 &&
               offsetof(CardAction, mode) == 4, "CardAction");

GAME_FN(0x58f640, CDECLCALL, uint16_t, Run_DrillBug, (CardAction *action)) {
    uint8_t buffer[256];

    if (action->mode & 4) return 0;

    if (Ask_RunStep != 0x80) {
        if (Dialog_Answer != 0) {
            uint32_t kind = CALL(Card_Kind, action->cardId);
            uint32_t picked = CALL(Selection_Build, action->flags & 1, kind, 0);
            if (picked != 0) {
                uint32_t player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_SHUFFLE_DECK, 1, 0, 0);

                uint32_t card = Selection_Cards;
                uint32_t serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_BRING_TO_DECK_TOP, PLACE_DECK, serial, 0);

                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_SHOW_TOP_CARD, KIND_PARASITE_PARACIDE, PLACE_DECK, 0);

                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_WAIT, 15, 0, 0);

                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_SHOW_TOP_CARD, KIND_PARASITE_PARACIDE, PLACE_DECK, 0);
            }
        }
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, action->cardId);
    if (CALL(Selection_Build, action->flags & 1, kind, 0) == 0) return 0;

    uint8_t seats = Duel_Seats;
    uint32_t player = action->flags & 1;
    uint32_t computer = (((uint32_t)seats >> 1) & 3) >> player;
    if (computer & 1) {
        Dialog_Answer = 1;
        return 0x7f;
    }

    uint32_t id = CALL(Card_FromKind, KIND_PARASITE_PARACIDE);
    uint32_t name = CALL(Card_Name, id);
    CALL(Format_ExpandString, buffer, 0x47, name);
    CALL(Dialog_SetText, buffer);
    CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
    return 0x7f;
}
