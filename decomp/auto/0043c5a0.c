#include "../types/card_pile.h"

/* adds a card: shows it if asked, takes the facing of the current top card, and makes the new card the top one */
GAME_FN(0x43c5a0, THISCALL, void, Pile_AddCard, (Pile *self, uint32_t card, uint32_t show_card)) {
    uint32_t spot, top, word, count;

    if ((uint8_t)show_card != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), PILE_SET_CARD), self, card);
    }

    spot = self->spot;
    if (((uint8_t)spot & 0x3e) == 0x1a) {
        top = 0;
    } else {
        top = CALL(Place_CountCards, spot & 1, (spot >> 1) & 0x1f);
        top = top - 1;
    }

    spot = self->spot;
    top = CALL(Card_IsFaceUp, spot & 1, (spot >> 1) & 0x1f, top);

    show_card = (show_card & 0xffffff00u) | (top != 0 ? 1u : 0u);

    spot = self->spot;
    CALL(Pile_SetPlace, self, spot & 1, (spot >> 1) & 0x1f, show_card);

    word = self->spot;
    count = self->count + 1;
    self->count = count;
    if (((uint8_t)word & 0x3e) != 0x1a) {
        self->spot = (uint16_t)(((((count + 0x3ff) << 6) ^ word) & 0x3fc0) ^ word);
    }
}
