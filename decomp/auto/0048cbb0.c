#include "../decomp.h"

GAME_FN(0x48cbb0, THISCALL, uint32_t, sub_48cbb0, (void *self, uint32_t flags)) {
    CALL_THIS(0x484bb0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
