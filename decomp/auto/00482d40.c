#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x482d40, THISCALL, uint32_t, SharedRef_DeleteKey, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructKey, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
