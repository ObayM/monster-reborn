#include "../decomp.h"

/* scalar deleting destructor: runs destructor, and frees the object when delete flag is set */
GAME_FN(0x45b3e0, THISCALL, uint32_t, TextImage_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TextImage_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
