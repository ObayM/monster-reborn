#include "../decomp.h"

/* vector deleting destructor: initialize vtable, then free if flags bit 0 set */
GAME_FN(0x549030, THISCALL, uint32_t *, Hook_Delete, (void *self, uint32_t flags)) {
    CALL(Hook_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return (uint32_t *)self;
}
