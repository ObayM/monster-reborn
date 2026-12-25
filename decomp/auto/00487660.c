#include "../decomp.h"

/* scalar deleting destructor: run destructor body, free memory if delete flag set, return this */
GAME_FN(0x487660, THISCALL, uint32_t, FusionMark_Delete, (void *self, uint32_t flags)) {
    CALL(FusionMark_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
