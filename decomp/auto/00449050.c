#include "../types/std.h"

/* the deleting destructor of the shuffle screen: runs the destructor and, if bit 0 of
 * flags is set, releases the object's storage */
GAME_FN(0x449050, THISCALL, uint32_t, SharedRef_DeleteShuffleScreen, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructQuestionWindow, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
