#include "../decomp.h"

/* scalar deleting destructor: destroys the object and optionally frees its memory */
GAME_FN(0x41c6b0, THISCALL, uint32_t, DetailScrollBar_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DetailScrollBar_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
