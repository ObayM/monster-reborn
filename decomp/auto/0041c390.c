#include "../decomp.h"

/* scalar-deleting destructor: run destructor, optionally free memory, return this */
GAME_FN(0x41c390, THISCALL, uint32_t, ScrollBar_DeleteCore, (uint32_t *self, uint32_t flags)) {
    CALL(ScrollBar_DestructCore, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
