#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if flag bit 0 is set */
GAME_FN(0x44b220, THISCALL, uint32_t, SharedRef_DeleteReplayEvent, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructReplayEvent, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
