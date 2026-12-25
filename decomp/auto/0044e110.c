#include "../types/std.h"

/* scalar deleting destructor: runs base cleanup, then frees `self` when the delete flag is set */
GAME_FN(0x44e110, THISCALL, uint32_t, SharedRef_DeletePopup, (SharedRef *self, uint8_t flags)) {
    CALL(SharedRef_DestructPopup, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
