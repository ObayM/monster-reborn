#include "../decomp.h"

/* destructor: runs base cleanup, then frees the object if the delete flag is set */
GAME_FN(0x417f20, THISCALL, uint32_t, SharedRef_DeleteBustUpPicture, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructBustUpPicture, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
