#include "../decomp.h"

/* scalar deleting destructor: runs destructor, frees object if flag bit 0 set */
GAME_FN(0x441470, THISCALL, uint32_t, DiscardDialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DiscardDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
