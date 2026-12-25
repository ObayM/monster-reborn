#include "../decomp.h"

/* MSVC scalar deleting destructor: runs the destructor and optionally frees the object */
GAME_FN(0x484cd0, THISCALL, uint32_t, SideDeckScreen_Delete, (void *self, uint8_t flags)) {
    CALL(SideDeckScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
