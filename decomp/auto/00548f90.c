#include "../types/pad.h"

/* Deleting destructor: destructs, then frees the object when the delete flag is set. */
GAME_FN(0x548f90, THISCALL, uint32_t, Buttons_Delete, (Buttons *self, uint32_t flags)) {
    CALL(Buttons_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
