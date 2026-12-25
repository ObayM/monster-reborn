#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the flag bit is set */
GAME_FN(0x54b0d0, THISCALL, uint32_t, MouseState_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(MouseState_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
