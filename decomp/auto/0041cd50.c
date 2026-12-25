#include "../decomp.h"

GAME_FN(0x41cd50, THISCALL, uint32_t, SharedRef_DeleteTextLayout, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructTextLayout, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
