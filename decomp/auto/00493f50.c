#include "../decomp.h"

/* destructor-thunk: runs the destructor and frees the object when the delete flag is set */
GAME_FN(0x493f50, THISCALL, uint32_t, ThreadObject_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(ThreadObject_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
