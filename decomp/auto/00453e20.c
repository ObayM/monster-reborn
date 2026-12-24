#include "../decomp.h"

GAME_FN(0x453e20, THISCALL, uint32_t, sub_453e20, (void *self, uint32_t flags)) {
    CALL_THIS(0x453e40, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
