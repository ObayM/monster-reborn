#include "../decomp.h"

/* deleting destructor for an exception object: destroy, then free if flag bit 0 set */
GAME_FN(0x5c5fa9, THISCALL, uint32_t, Exception_Delete, (void *self, uint32_t flag)) {
    CALL(Exception_Destruct, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
