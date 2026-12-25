#include "../types/std.h"

/* scalar deleting destructor: runs the real destructor, then frees the object when the flag bit 0 is set */
GAME_FN(0x41cd50, THISCALL, uint32_t, SharedRef_DeleteTextLayout, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructTextLayout, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
