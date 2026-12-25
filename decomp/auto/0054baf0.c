#include "../decomp.h"

/* scalar deleting destructor: runs destructor, frees object if flag bit 0 set */
GAME_FN(0x54baf0, THISCALL, uint32_t, NoMovie_Delete, (void *self, uint32_t flags)) {
    CALL(MovieBase_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
