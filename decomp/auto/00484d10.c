#include "../decomp.h"

GAME_FN(0x484d10, THISCALL, uint32_t, sub_484d10, (void *self, uint32_t flags)) {
    CALL(sub_485f30, self);
    if ((uint8_t)flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
