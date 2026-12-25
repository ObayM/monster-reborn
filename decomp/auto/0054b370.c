#include "../decomp.h"

/* scalar deleting destructor: destruct, and free if the caller asked for it */
GAME_FN(0x54b370, THISCALL, uint32_t, SoftCursor_Delete, (uint32_t self, uint32_t flags)) {
    CALL(SoftCursor_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
