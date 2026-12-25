#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object when asked to */
GAME_FN(0x484d10, THISCALL, uint32_t, EndingScreen_Delete, (void *self, uint32_t flags)) {
    CALL(EndingScreen_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
