#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor and optionally frees the object */
GAME_FN(0x5c1db6, THISCALL, uint32_t, OutOfRange_Delete, (void *self, uint32_t flags)) {
    CALL(OutOfRange_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
