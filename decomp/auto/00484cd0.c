#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object when asked to */
GAME_FN(0x484cd0, THISCALL, uint32_t, SideDeckScreen_Delete, (uint8_t *self, uint8_t flags)) {
    CALL(SideDeckScreen_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
