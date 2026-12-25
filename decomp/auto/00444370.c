#include "../decomp.h"

/* scalar deleting destructor: runs base cleanup, then frees the object when flag bit 0 is set */
GAME_FN(0x444370, THISCALL, uint32_t, SharedRef_DeleteSession, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructSession, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
