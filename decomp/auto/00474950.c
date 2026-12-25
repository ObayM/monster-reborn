#include "../decomp.h"

/* constructor-style init; optionally frees/cleans up the object when bit 0 of the flags is set */
GAME_FN(0x474950, THISCALL, uint32_t, WarningWindow_Delete, (void *self, uint32_t flags)) {
    CALL(WarningWindow_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
