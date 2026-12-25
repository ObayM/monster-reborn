#include "../types/deck_store.h"

/* Clears the write buffer, reads my or the opponent's deck into it, then saves it to the file. */
GAME_FN(0x44a830, THISCALL, uint32_t, DeckStore_SaveDeck,
        (DeckStore *self, uint32_t mode, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length,
         uint32_t name_room)) {
    Buffer *buffer = &self->buffer;
    uint32_t name[4];
    uint32_t status;

    CALL(ByteBuffer_BeginWrite, buffer);
    FIELD(uint8_t, self, 0x28) = 1;
    FIELD(uint32_t, self, 0x2c) = 0;
    buffer->length = (uint32_t)buffer->data;

    if (mode == 0) {
        CALL(DeckStore_ReadMyDeck, self, 0);
    } else if (mode == 1) {
        CALL(DeckStore_ReadOpponentDeck, self);
    }

    name[0] = (uint32_t)(uint8_t)name_alloc;
    name[1] = 0;
    name[2] = 0;
    name[3] = 0;
    CALL(String_AssignSub, name, STACK_ARGS(uint32_t, 1), 0, String_NoPosition);

    status = CALL(ByteBuffer_SaveFile, buffer, name[0], name[1], name[2], name[3]);
    CALL(ByteBuffer_BeginWrite, buffer);

    if (name_text != 0) {
        uint8_t *block = name_text - 1;
        uint8_t users = block[0];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, block);
        } else {
            block[0] = users - 1;
        }
    }
    return status;
}
