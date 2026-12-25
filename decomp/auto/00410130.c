#include "../decomp.h"

GAME_FN(0x410130, THISCALL, uint32_t, sub_410130, (void *self, uint32_t flags)) {
    CALL(sub_4100a0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
