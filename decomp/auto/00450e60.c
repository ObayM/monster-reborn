#include "../decomp.h"

/* constructor-like setup; optionally frees/deletes the object when flag bit 0 is set */
GAME_FN(0x450e60, THISCALL, uint32_t, BreakEffect_Delete, (void *self, uint32_t flags)) {
    CALL(BreakEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
