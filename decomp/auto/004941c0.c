#include "../types/std.h"

/* destroys a vector of 8-byte entries (flag byte + owned pointer), frees the buffer and resets it */
GAME_FN(0x4941c0, THISCALL, void, Vector_FreeEntries, (Vector *self)) {
    uint8_t *entry = self->first;
    uint8_t *end = self->last;
    for (; entry != end; entry += 8) {
        if (*entry != 0) {
            CALL(Mem_Free, FIELD(uint32_t, entry, 4));
        }
    }
    CALL(Mem_Free, self->first);
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
}
