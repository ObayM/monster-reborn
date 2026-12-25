#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x451810, THISCALL, void *, DuelStartEffect_Delete, (void *self, uint32_t flags)) {
    CALL(DuelStartEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
