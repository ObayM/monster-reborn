#include "../decomp.h"

GAME_FN(0x4573b0, THISCALL, uint32_t, sub_4573b0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4573d0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
