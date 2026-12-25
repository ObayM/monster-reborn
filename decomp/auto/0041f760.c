#include "../decomp.h"

/* destructor-like wrapper: runs cleanup, then optionally frees the object */
GAME_FN(0x41f760, THISCALL, uint32_t, ChainMark_Delete, (uint32_t self, uint32_t flags)) {
    CALL(ChainMark_Destruct, (void *)self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
