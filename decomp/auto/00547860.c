#include "../types/pad.h"

/* scalar deleting destructor: runs the destructor, then frees the object if asked to */
GAME_FN(0x547860, THISCALL, uint32_t, Pad_Delete, (Pad *self, uint32_t flags)) {
    CALL(Pad_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
