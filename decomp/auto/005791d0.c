#include "../types/duel.h"

/* Summons the first card of the kind from the player's deck, face up. */
GAME_FN(0x5791d0, CDECLCALL, uint32_t, Deck_SummonKind, (uint32_t player, uint32_t kind, uint32_t copy))
{
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    uint32_t card = ADDR(Player_Deck) + off;
    /* the word at Player_HandCount holds hand_count and deck_count */
    uint32_t counts = (uint32_t)*(volatile uint16_t *)(ADDR(Player_HandCount) + off);
    int32_t i = 0;

    if ((counts & 0xff00) == 0) {
        return 0;
    }

    for (;;) {
        uint32_t wanted = CALL(Card_FromKind, kind);
        uint32_t id = (uint32_t)*(volatile uint16_t *)card & 0xfff;
        if (CALL(Card_SameName, id, wanted) != 0) {
            uint32_t word = *(volatile uint32_t *)card;
            uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
            CALL(Event_PutOnField, player, PLACE_DECK, serial, player, copy, 1, 0);
            return 1;
        }
        counts = (uint32_t)*(volatile uint16_t *)(ADDR(Player_HandCount) + off);
        i = i + 1;
        card = card + 4;
        if (!(i < (int32_t)(counts >> 8))) {
            return 0;
        }
    }
}
