#include "../decomp.h"

/* calls a base initializer, then optionally frees the object, and returns the object pointer */
GAME_FN(0x48c380, THISCALL, uint32_t, Balloon_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Balloon_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
