#include "../decomp.h"

GAME_FN(0x453e20, THISCALL, uint32_t, ExodiaEffect_Delete, (void *self, uint32_t flags)) {
    CALL(ExodiaEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
