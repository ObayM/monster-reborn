#include "../decomp.h"

/* destroys the object, then optionally frees its storage */
GAME_FN(0x47c2a0, THISCALL, uint32_t, SharedRef_DeleteTextFactory, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructTextFactory, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
