#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object when flag bit 0 is set */
GAME_FN(0x5482f0, THISCALL, uint32_t, PadList_Delete, (uint32_t self, uint8_t flags)) {
    CALL(PadList_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
