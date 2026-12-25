#include "../decomp.h"

/* deleting destructor: runs destructor body, optionally frees the object */
GAME_FN(0x411870, THISCALL, uint32_t, FPS_Delete, (void *self, uint32_t flags)) {
    CALL(FPS_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
