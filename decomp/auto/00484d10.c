#include "../decomp.h"

GAME_FN(0x484d10, THISCALL, uint32_t, sub_484d10, (void *self, uint32_t flags)) {
    CALL_THIS(0x485f30, self);
    if ((uint8_t)flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
