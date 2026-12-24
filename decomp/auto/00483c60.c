#include "../decomp.h"

GAME_FN(0x483c60, THISCALL, uint32_t, sub_483c60, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x483c80, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
