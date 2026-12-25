#include "../cards.h"

typedef struct EventSlot EventSlot;
struct EventSlot {
    uint16_t id;      /* 0x00 */
    uint16_t place;   /* 0x02  bit 0 the player, bits 1 to 5 the place */
    uint8_t flags;    /* 0x04 */
};
_Static_assert(offsetof(EventSlot, id) == 0 &&
               offsetof(EventSlot, place) == 2 &&
               offsetof(EventSlot, flags) == 4, "EventSlot");

/* asks for a monster and sends every card of its kind to the graveyard */
GAME_FN(0x585640, CDECLCALL, uint16_t, Run_GaleDogra, (EventSlot *item)) {
    if (item->flags & 4)
        return 0;

    uint8_t step = Ask_RunStep;

    if (step == 0x7e) {   /* the card has been picked, send its kind to the graveyard */
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t kind = (uint16_t)CALL(Card_Kind, *(uint16_t *)(uintptr_t)entry & 0xfff);
        CALL(Deck_SendKindToGrave, item->place & 1, kind, 0, 0);
        return 0;
    }

    if (step == 0x7f) {   /* ask the player to pick a card */
        uint32_t kind = (uint16_t)CALL(Card_Kind, item->id);
        CALL(Selection_Open, item->place & 1, 6, kind, 0);
        return 0x7e;
    }

    if (step == 0x80) {
        uint32_t player = item->place & 1;
        if (PLAYER_OF(player)->fusion_count == 0)
            return 0;
        if (COMPUTER(player)) {
            CALL(Cpu_PickCard, player, item->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x1b);
        return 0x7f;
    }

    return 0;
}
