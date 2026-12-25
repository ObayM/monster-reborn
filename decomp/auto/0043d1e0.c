#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free if flag bit 0 set */
GAME_FN(0x43d1e0, THISCALL, uint32_t, Pile_Delete, (void *self, uint32_t flags)) {
    CALL(BanishedPile_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
