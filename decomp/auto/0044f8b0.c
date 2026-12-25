#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object */
GAME_FN(0x44f8b0, THISCALL, uint32_t, SummonEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(SummonEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
