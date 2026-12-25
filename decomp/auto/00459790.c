#include "../decomp.h"

GAME_FN(0x459790, THISCALL, uint32_t, sub_459790, (uint8_t *self, uint32_t flags)) {
    CALL(sub_4597d0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
