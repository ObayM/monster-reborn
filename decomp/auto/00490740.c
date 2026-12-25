#include "../decomp.h"

/* scalar deleting destructor of the thread base: resets the vtable, frees when asked */
GAME_FN(0x490740, THISCALL, uint32_t, Music_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(Music_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
