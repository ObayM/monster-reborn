#include "../decomp.h"

GAME_FN(0x4508f0, THISCALL, uint32_t, sub_4508f0_4508f0, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x450910, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
