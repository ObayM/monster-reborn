#include "../decomp.h"

/* scalar deleting destructor: sets vtable, frees object when flags bit 0 is set, returns this */
GAME_FN(0x490740, THISCALL, uint32_t, Music_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *self = STR(0x5dbed0, "$<\\");
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
