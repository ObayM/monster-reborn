#include "../decomp.h"

/* destructor, then frees the object when the delete flag is set */
GAME_FN(0x54adf0, THISCALL, uint32_t, Mouse_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Mouse_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
