#include "../decomp.h"

/* sets vtable and optionally frees the object */
GAME_FN(0x492640, THISCALL, uint32_t *, WavFile_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *(uint32_t *)self = ADDR(WavFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
