#include "../decomp.h"

/* constructs the object, frees it if the low flag bit is set, and returns its address */
GAME_FN(0x48d4a0, THISCALL, uint32_t, Tutorial_Delete, (void *self, uint32_t flags)) {
    CALL(Tutorial_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
