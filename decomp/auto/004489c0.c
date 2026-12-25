#include "../decomp.h"

GAME_FN(0x4489c0, THISCALL, uint32_t, sub_4489c0, (void *self, uint32_t flags)) {
    CALL(sub_4489e0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
