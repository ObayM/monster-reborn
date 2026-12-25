#include "../decomp.h"

/* scalar-deleting destructor: runs the destructor, then frees the object when the delete flag is set */
GAME_FN(0x41c350, THISCALL, uint32_t, Control_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Control_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
