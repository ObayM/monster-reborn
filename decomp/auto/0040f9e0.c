#include "../types/deck_store.h"

/* scalar-deleting destructor: destructs and frees the object itself when asked */
GAME_FN(0x40f9e0, THISCALL, uint32_t, Buffer_Delete, (Buffer *self, uint32_t flags)) {
    CALL(Buffer_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
