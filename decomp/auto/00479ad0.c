#include "../decomp.h"

/* scalar deleting destructor: run the destructor, then free the object if flag bit 0 is set */
GAME_FN(0x479ad0, THISCALL, uint32_t, GameKeys_Delete, (void *self, uint32_t flags)) {
    CALL(GameKeys_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
