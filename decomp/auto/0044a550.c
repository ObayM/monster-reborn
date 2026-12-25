#include "../types/deck_store.h"

/* Version stamp and my deck from the stream. */
GAME_FN(0x44a550, THISCALL, uint32_t, DeckStore_ReadMyDeck, (DeckStore *self, uint32_t skip)) {
    if (FIELD(uint8_t, self, 0x28) == 0) {
        uint8_t buf[8];
        buf[0] = 1;
        FIELD(uint32_t, buf, 4) = 0;
        uint32_t *cursor = &FIELD(uint32_t, self, 0x2c);
        for (int i = 0; i < 8; i++)
            buf[i] = self->buffer.data[(*cursor)++];
        if ((uint8_t)skip == 0 && CALL(CryptHeader_Differs, RunStamp_Instance, buf) != 0)
            return 10;
    } else {
        uint8_t *stamp = (uint8_t *)(RunStamp_Instance + 4);
        for (int i = 0; i < 8; i++)
            CALL(Vector_InsertByte, &self->buffer.flag, self->buffer.length, stamp + i);
    }
    CALL(Stream_XferDeck, &self->buffer, ADDR(Deck_Main));
    if (FIELD(uint8_t, self, 0x28) == 0 && CALL(Deck_RemoveForbidden) != 0)
        return 0xb;
    return 0;
}
