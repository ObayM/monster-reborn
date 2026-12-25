#include "../decomp.h"

/* destructor-like wrapper: runs the destructor, then optionally frees the memory */
GAME_FN(0x41f760, THISCALL, uint32_t, ChainMark_Delete, (void *self, uint32_t flags)) {
    CALL(ChainMark_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
