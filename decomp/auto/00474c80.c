#include "../decomp.h"

/* deleting destructor: runs the destructor, optionally frees the object, returns this */
GAME_FN(0x474c80, THISCALL, uint32_t, WarningScrollBar_Delete, (void *self, uint32_t flags)) {
    CALL(WarningScrollBar_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
