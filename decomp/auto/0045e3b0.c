#include "../decomp.h"

/* constructor/finalizer wrapper: runs init then, if flag bit 0 set, destroys via Mem_Free */
GAME_FN(0x45e3b0, THISCALL, uint32_t, sub_45e3b0, (void *self, uint32_t flag)) {
    CALL(sub_44d3e0, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
