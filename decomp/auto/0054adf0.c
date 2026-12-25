#include "../decomp.h"

GAME_FN(0x54adf0, THISCALL, uint32_t, CleanupIfFlagged_54adf0, (uint32_t self, uint32_t flags)) {
    CALL(sub_54ae10, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
