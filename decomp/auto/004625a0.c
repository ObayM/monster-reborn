#include "../decomp.h"

/* scalar deleting destructor: run cleanup, then free if flag bit 0 set */
GAME_FN(0x4625a0, THISCALL, uint32_t, SortPanel_Delete, (void *self, uint32_t flags)) {
    CALL(SortPanel_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
