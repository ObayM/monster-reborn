#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, frees memory if flag bit 0 set */
GAME_FN(0x4a6aa0, THISCALL, uint32_t, DirectSound_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DirectSound_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
