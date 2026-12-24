#include "../decomp.h"

GAME_FN(0x54adf0, THISCALL, uint32_t, CleanupIfFlagged_54adf0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x54ae10, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
