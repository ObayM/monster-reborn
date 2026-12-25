#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if the low bit of flags is set */
GAME_FN(0x477d50, THISCALL, uint32_t, SharedRef_DeleteNumber, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructNumber, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
