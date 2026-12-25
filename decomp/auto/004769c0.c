#include "../decomp.h"

/* destructs the balance and frees it when the caller asks for it */
GAME_FN(0x4769c0, THISCALL, uint32_t, SideBalance_Delete, (void *self, uint32_t flags)) {
    CALL(SideBalance_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
