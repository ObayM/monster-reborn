#include "../decomp.h"

GAME_FN(0x43da90, THISCALL, uint32_t, sub_43da90, (uint32_t self, uint32_t flags)) {
    CALL(sub_43dab0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
