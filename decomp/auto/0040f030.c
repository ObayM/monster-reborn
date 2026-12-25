#include "../decomp.h"

/* scalar deleting destructor of the base class: runs the destructor, frees the object when the low flag bit is set */
GAME_FN(0x40f030, THISCALL, uint32_t, ImageList_DeleteBase, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x40f020, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
