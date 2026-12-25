#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object when the low flag bit is set */
GAME_FN(0x448990, THISCALL, uint32_t, ScrollBar_DeleteBase, (void *self, uint32_t flags)) {
    CALL(ScrollBar_DestructBase, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
