#include "../decomp.h"

/* scalar deleting destructor: run base destructor, and free this if the delete flag is set */
GAME_FN(0x486240, THISCALL, uint32_t, SharedRef_DeleteMessageBox, (void *self, uint8_t flags)) {
    CALL(SharedRef_DestructMessageBox, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
