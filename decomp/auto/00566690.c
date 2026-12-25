#include "../decomp.h"

/* destroys the window, then frees the object when the caller asked for it */
GAME_FN(0x566690, THISCALL, uint32_t *, Window_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(Window_Destroy, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
