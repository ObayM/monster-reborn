#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the delete flag is set */
GAME_FN(0x54d430, THISCALL, uint32_t *, Mutex_Delete, (uint32_t *self, int32_t flags)) {
    CALL(Mutex_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
