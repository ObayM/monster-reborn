#include "../decomp.h"

/* scalar deleting destructor: runs destructor then frees if flag bit 0 set */
GAME_FN(0x547860, THISCALL, uint32_t, Pad_Delete, (void *self, uint32_t flags)) {
    CALL(Pad_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
