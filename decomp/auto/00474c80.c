#include "../decomp.h"

/* Deleting destructor: runs the destructor, then frees the object if asked to */
GAME_FN(0x474c80, THISCALL, uint32_t, WarningScrollBar_Delete, (void *self, uint32_t flags)) {
    CALL(WarningScrollBar_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
