#include "../decomp.h"

/* calls a base cleanup and, when the flags bit 0 is set, frees the object; returns this */
GAME_FN(0x477db0, THISCALL, uint32_t, SharedRef_DeleteSideBalance, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructSideBalance, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
