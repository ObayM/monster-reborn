#include "../types/deck_store.h"

/* Loads the deck file into the write buffer, then reads my or the opponent's deck out of it. */
GAME_FN(0x44a920, THISCALL, uint32_t, DeckStore_LoadDeck,
        (DeckStore *self, int32_t mode, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length,
         uint32_t name_room, uint32_t skip)) {
    uint32_t path[4];
    uint32_t status;

    path[0] = 0;
    *(uint8_t *)&path[0] = (uint8_t)name_alloc;
    path[1] = 0;
    path[2] = 0;
    path[3] = 0;
    CALL(String_AssignSub, path, STACK_ARGS(uint32_t, 1), 0, String_NoPosition);
    status = CALL(ByteBuffer_LoadFile, &self->buffer, path[0], path[1], path[2], path[3]);
    self->unknown_88 = status;

    if (status == 0) {
        FIELD(uint8_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x2c) = 0;
        if (mode == 0) {
            status = CALL(DeckStore_ReadMyDeck, self, skip);
            self->unknown_88 = status;
        } else if (mode == 1) {
            status = CALL(DeckStore_ReadOpponentDeck, self);
            self->unknown_88 = status;
        }
    }

    CALL(ByteBuffer_BeginWrite, &self->buffer);
    status = self->unknown_88;
    Text_Release(name_text);
    return status;
}
