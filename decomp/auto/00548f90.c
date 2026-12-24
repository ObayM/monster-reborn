#include "../decomp.h"

GAME_FN(0x548f90, THISCALL, uint32_t, sub_548f90, (void *self, uint32_t flags)) {
    CALL_THIS(0x548fb0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
