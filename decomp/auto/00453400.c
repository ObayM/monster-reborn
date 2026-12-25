#include "../decomp.h"

/* scalar deleting destructor: run destructor body, free if flag bit 0 set, return this */
GAME_FN(0x453400, THISCALL, uint32_t, ShuffleEffect_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(ShuffleEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
