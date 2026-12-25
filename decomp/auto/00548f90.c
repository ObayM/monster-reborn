#include "../decomp.h"

GAME_FN(0x548f90, THISCALL, uint32_t, Buttons_Delete, (void *self, uint32_t flags)) {
    CALL(Buttons_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
