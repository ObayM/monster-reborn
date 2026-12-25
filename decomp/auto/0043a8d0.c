#include "../decomp.h"

/* deleting destructor: runs the destructor body, then frees the object when the delete flag is set */
GAME_FN(0x43a8d0, THISCALL, uint32_t, ScrollBar_Delete, (void *self, uint32_t flags)) {
    CALL(ScrollBar_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
