#include "../decomp.h"

GAME_FN(0x47c490, THISCALL, uint32_t, sub_47c490, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x44cc40, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
