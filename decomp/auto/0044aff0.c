#include "../types/deck_store.h"

/* Empties the buffer, writes everything into it and saves it to the file named by the
 * by-value string name0..name3. */
GAME_FN(0x44aff0, THISCALL, uint32_t, DeckStore_SaveReplay,
        (DeckStore *self, uint32_t name0, uint32_t name1, uint32_t name2, uint32_t name3)) {
    String *path = STACK_ARGS(String, 0);
    Buffer *buffer = &self->buffer;
    uint32_t name[4] = { 0 };       /* room for the file name as a by-value string */

    CALL(ByteBuffer_BeginWrite, buffer);
    self->unknown_28[0] = 1;                        /* write through the decoding vector */
    FIELD(uint32_t, self, 0x2c) = 0;                /* the stream position back to the start */
    FIELD(uint32_t, buffer, 0xc) = FIELD(uint32_t, buffer, 8);  /* the byte vector starts empty */

    if (CALL(DeckStore_XferReplay, self, 0) != 0) {
        Text_Release(path->text);
        return 1;
    }

    *(uint8_t *)name = path->alloc;
    CALL(String_AssignSub, name, path, 0, String_NoPosition);
    uint32_t failed = CALL(ByteBuffer_SaveFile, buffer, name[0], name[1], name[2], name[3]);
    CALL(ByteBuffer_BeginWrite, buffer);
    Text_Release(path->text);
    return failed;
}
