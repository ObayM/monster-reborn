#include "../decomp.h"

/* constructor that optionally frees the object when bit 0 of the flag is set */
GAME_FN(0x4a7b80, THISCALL, uint32_t, SharedRef_DeleteRect, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructRect, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
