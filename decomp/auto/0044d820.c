#include "../decomp.h"

/* scalar deleting destructor: runs the class destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x44d820, THISCALL, uint32_t, Screen_DeleteBase, (void *self, uint32_t flags)) {
    CALL(Screen_DestructBase, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
