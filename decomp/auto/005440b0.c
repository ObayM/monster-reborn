#include "../decomp.h"

/* Scalar deleting destructor: runs the base destructor and optionally frees. */
GAME_FN(0x5440b0, THISCALL, uint32_t, SharedBuffer_Delete, (void *self, uint32_t flags)) {
    CALL(SharedBuffer_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
