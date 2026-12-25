#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if asked to */
GAME_FN(0x549310, THISCALL, uint32_t, GdiHook_Delete, (uint32_t self, uint32_t flags)) {
    CALL(GdiHook_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
