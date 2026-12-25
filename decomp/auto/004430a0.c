#include "../decomp.h"

/* scalar deleting destructor: destroys the object then, if the low flag bit is set, frees it */
GAME_FN(0x4430a0, THISCALL, uint32_t, SharedRef_DeleteButton, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructButton, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
