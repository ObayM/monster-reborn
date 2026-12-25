#include "../decomp.h"

/* sets the object's vtable, then destroys it when the low flag bit is set; returns self */
GAME_FN(0x5477a0, THISCALL, uint32_t, PadDevice_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(PadDevice_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
