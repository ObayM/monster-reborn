#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, optionally frees, returns this */
GAME_FN(0x45ba60, THISCALL, uint32_t, SharedRef_DeleteTextPicture, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructTextPicture, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
