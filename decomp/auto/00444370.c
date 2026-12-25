#include "../types/std.h"

/* scalar deleting destructor: runs the shared reference cleanup, then frees the object when flag bit 0 is set */
GAME_FN(0x444370, THISCALL, uint32_t, SharedRef_DeleteSession, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructSession, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
