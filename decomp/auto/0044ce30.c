#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free the object if flag bit 0 is set */
GAME_FN(0x44ce30, THISCALL, uint32_t, ChainMarks_Delete, (uint32_t self, uint32_t flags)) {
    CALL(ChainMarks_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
