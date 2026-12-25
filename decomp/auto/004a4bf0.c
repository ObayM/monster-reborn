#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object when the low flag bit is set, returns this */
GAME_FN(0x4a4bf0, THISCALL, uint32_t, Dib_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Dib_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
