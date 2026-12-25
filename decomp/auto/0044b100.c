#include "../types/deck_store.h"

/* copies a substring of a by-value string argument into a temporary string, forwards it, then releases the argument's refcounted buffer */
GAME_FN(0x44b100, THISCALL, uint32_t, DeckStore_LoadReplay,
        (DeckStore *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    String *replay_name = STACK_ARGS(String, 0);   /* the by-value std::string argument */
    uint32_t temp[4];
    uint32_t result;

    /* the temporary string handed on, itself by value: only its allocator byte is set, the padding stays unset */
    *(uint8_t *)temp = (uint8_t)arg1;
    temp[1] = 0;
    temp[2] = 0;
    temp[3] = 0;
    CALL(String_AssignSub, temp, replay_name, 0, String_NoPosition);

    result = CALL(ByteBuffer_LoadFile, &self->buffer, temp[0], temp[1], temp[2], temp[3]);
    if (result == 0) {
        self->unknown_28[0] = 0;
        FIELD(uint32_t, self, 0x2c) = 0;
        result = CALL(DeckStore_XferReplay, self, arg5);
        if (result == 0) {
            uint32_t first_entry = (uint32_t)(uintptr_t)self->entries.first;
            self->unknown_8c = 1;
            FIELD(uint32_t, self, 0x30) = first_entry;
        }
    }

    CALL(ByteBuffer_BeginWrite, &self->buffer);

    uint32_t text = (uint32_t)(uintptr_t)replay_name->text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    return result;
}
