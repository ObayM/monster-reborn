#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x48fc10, THISCALL, uint32_t *, StreamBuffer_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *(uint32_t *)self = ADDR(StreamBuffer_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
