#include "../decomp.h"

/* scalar deleting destructor: runs base cleanup, then frees `self` when the delete flag is set */
GAME_FN(0x44e110, THISCALL, uint32_t, SharedRef_DeletePopup, (uint32_t self, uint8_t flags)) {
    CALL(SharedRef_DestructPopup, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
