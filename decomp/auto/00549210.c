#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, optionally frees object, returns this */
GAME_FN(0x549210, THISCALL, uint32_t, OverHook_Delete, (uint32_t self, uint32_t flags)) {
    CALL(OverHook_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
