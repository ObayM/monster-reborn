#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it if the delete flag is set */
GAME_FN(0x415f10, THISCALL, uint32_t, BustUpResult_DeleteBase, (void *self, uint32_t flags)) {
    CALL(BustUpResult_DestructBase, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
