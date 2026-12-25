#include "../decomp.h"

GAME_FN(0x4489c0, THISCALL, uint32_t, Match_DeleteBanner, (void *self, uint32_t flags)) {
    CALL(Match_DestructBanner, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
