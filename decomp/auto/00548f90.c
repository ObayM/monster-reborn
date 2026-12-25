#include "../decomp.h"

GAME_FN(0x548f90, THISCALL, uint32_t, sub_548f90, (void *self, uint32_t flags)) {
    CALL(InitVtable_548fb0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
