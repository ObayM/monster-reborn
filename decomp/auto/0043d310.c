#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x43d310, THISCALL, uint32_t, BanishedPile_Delete, (void *self, uint32_t flags)) {
    CALL(Pile_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
