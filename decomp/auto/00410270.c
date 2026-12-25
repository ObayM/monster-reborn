#include "../types/deck_store.h"

/* clears the trailing fields, runs the buffer, then destroys every deck entry and empties the vector */
GAME_FN(0x410270, THISCALL, void, DeckStore_Reset, (DeckStore *self)) {
    self->unknown_88 = 0;
    self->unknown_8c = 0;
    CALL(ByteBuffer_BeginWrite, &self->buffer);
    uint8_t *end = self->entries.last;
    uint8_t *begin = self->entries.first;
    for (uint8_t *p = begin; p != end; p += 0x10) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, p, 0), 0), p, 0);
    }
    self->entries.last = begin;
}
