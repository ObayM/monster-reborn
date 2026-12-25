#include "../types/deck_store.h"

/* Removes the cards a deck list may not contain, pulling the last cards forward. */
static void PruneForbidden(uint16_t *cards, uint16_t *count)
{
    for (int i = 0; i < *count; i++) {
        if (CALL(Card_GetLimit, cards[i]) == 0) {
            uint16_t last = --*count;
            cards[i] = cards[last];
        }
    }
}

/* Opponent's deck from the stream, then forbidden cards dropped from the deck lists. */
GAME_FN(0x44a690, THISCALL, uint32_t, DeckStore_ReadOpponentDeck, (DeckStore *self)) {
    if (FIELD(uint8_t, self, 0x28) != 0) {
        uint8_t *stamp = (uint8_t *)(RunStamp_Instance + 4);
        for (int i = 0; i < 8; i++)
            CALL(Vector_InsertByte, &self->buffer.flag, self->buffer.length, stamp + i);
    } else {
        uint8_t buf[8];
        buf[0] = 1;
        FIELD(uint32_t, buf, 4) = 0;
        uint32_t *cursor = &FIELD(uint32_t, self, 0x2c);
        for (int i = 0; i < 8; i++)
            buf[i] = self->buffer.data[(*cursor)++];
    }
    CALL(Stream_XferDeck, &self->buffer, ADDR(Deck_Opponent));
    if (FIELD(uint8_t, self, 0x28) == 0) {
        PruneForbidden((uint16_t *)ADDR(Deck_Opponent), &Net_DeckCount);
        PruneForbidden((uint16_t *)ADDR(Net_DeckBuffer), &Deck_OpponentCount);
    }
    return 0;
}
