#include "../decomp.h"

GAME_FN(0x40fa00, THISCALL, uint32_t, sub_40fa00, (uint32_t *self)) {
    *self = 0x5da5a8;
    return CALL(sub_54b0f0, self);
}
