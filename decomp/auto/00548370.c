#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object when flag bit 0 is set */
GAME_FN(0x548370, THISCALL, uint32_t, DirectPad_Delete, (uint32_t self, uint32_t flags))
{
    CALL(DirectPad_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
