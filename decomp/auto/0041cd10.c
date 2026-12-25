#include "../types/std.h"

/* scalar deleting destructor: runs the real destructor, then frees the object when the flag bit 0 is set */
GAME_FN(0x41cd10, THISCALL, uint32_t, SharedRef_DeleteMouse, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructMouse, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
