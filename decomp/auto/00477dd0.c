#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the delete flag is set */
GAME_FN(0x477dd0, THISCALL, uint32_t, SharedRef_DeleteString, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructString, self);
    if (((uint8_t)flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
