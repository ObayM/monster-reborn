#include "../decomp.h"

/* scalar deleting destructor: run destructor, free if flags bit 0 set */
GAME_FN(0x44ff80, THISCALL, uint32_t, SpSummonEffect_Delete, (void *self, uint32_t flags)) {
    CALL(SpSummonEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
