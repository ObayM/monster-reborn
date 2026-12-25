#include "../types/deck_store.h"

/* Takes the deck that sits behind the trunk in the trunk file. */
GAME_FN(0x44ab40, THISCALL, uint32_t, DeckStore_LoadTrunkDeck, (DeckStore *self, String *source)) {
    /* an empty std::string that copies the source's allocator byte, handed to ByteBuffer_LoadFile by value */
    volatile uint32_t path[4];
    path[0] = (ORIG_STACK(uint32_t, 0x0) & 0xffffff00u) | (uint32_t)source->alloc;
    path[1] = 0;
    path[2] = 0;
    path[3] = 0;

    CALL(String_AssignSub, path, source, 0, String_NoPosition);

    self->unknown_88 = CALL(ByteBuffer_LoadFile, &self->buffer, path[0], path[1], path[2], path[3]);

    if (self->unknown_88 == 0) {
        uint8_t *start = self->buffer.data;
        /* size of the loaded data, as the difference of the two buffer positions */
        int32_t size = start ? (int32_t)(self->buffer.length - (uint32_t)start) : 0;

        FIELD(uint8_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x2c) = 0;

        if (size > 0x13c6) {
            uint32_t count = 0x13c6;
            do {
                CALL(ByteBuffer_TransferByte, &self->buffer, &source);
                count--;
            } while (count != 0);
            self->unknown_88 = CALL(DeckStore_ReadMyDeck, self, 1);
            CALL(ByteBuffer_BeginWrite, &self->buffer);
            return self->unknown_88;
        }
        Deck_MainCount = 0;
        Deck_FusionCount = 0;
        Deck_SideCount = 0;
    }

    CALL(ByteBuffer_BeginWrite, &self->buffer);
    return self->unknown_88;
}
