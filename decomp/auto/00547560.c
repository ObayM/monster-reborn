#include "../decomp.h"

/* scalar deleting destructor: runs cleanup, frees object when flags bit 0 set, returns this */
GAME_FN(0x547560, THISCALL, uint32_t, Slide_Delete, (void *self, uint32_t flags)) {
    CALL(Slide_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
