#include "../decomp.h"

/* destructor with optional deleting thunk: always runs dtor, frees when flag bit 0 set */
GAME_FN(0x412700, THISCALL, uint32_t, SharedRef_DeleteLayer, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructLayer, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
