#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees `self` when the low flag bit is set */
GAME_FN(0x40f000, THISCALL, uint32_t, ImageList_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(ImageList_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
