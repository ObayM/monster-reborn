#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if asked to */
GAME_FN(0x549210, THISCALL, uint32_t, OverHook_Delete, (uint32_t self, uint32_t flags)) {
    CALL(OverHook_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
