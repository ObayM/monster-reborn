#include "../decomp.h"

GAME_FN(0x410620, THISCALL, uint32_t, sub_410620, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x410320, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
