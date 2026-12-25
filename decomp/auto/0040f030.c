#include "../decomp.h"

/* runs the destructor then, if flag bit 0 is set, frees the object */
GAME_FN(0x40f030, THISCALL, uint32_t, ImageList_DeleteBase, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x40f020, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
