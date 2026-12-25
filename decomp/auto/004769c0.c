#include "../decomp.h"

/* destructor-like cleanup; frees the object when the delete flag is set and returns this */
GAME_FN(0x4769c0, THISCALL, uint32_t, SideBalance_Delete, (void *self, uint32_t flags)) {
    CALL(SideBalance_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
