#include "../decomp.h"

/* scalar deleting destructor: runs base cleanup and conditionally frees the object */
GAME_FN(0x484a00, THISCALL, uint32_t, DeckEdit_Delete, (void *self, uint32_t flags)) {
    CALL(DeckEdit_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
