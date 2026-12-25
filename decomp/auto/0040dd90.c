#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x40dd90, THISCALL, uint32_t, Layout_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Layout_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
