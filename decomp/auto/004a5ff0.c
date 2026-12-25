#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if the delete flag is set */
GAME_FN(0x4a5ff0, THISCALL, uint32_t, DirectDraw_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(DirectDraw_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
