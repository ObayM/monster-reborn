#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object when the delete flag is set */
GAME_FN(0x449050, THISCALL, uint32_t, SharedRef_DeleteShuffleScreen, (uint32_t *self, uint32_t flags)) {
    CALL(SharedRef_DestructQuestionWindow, self);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return (uint32_t)self;
}
