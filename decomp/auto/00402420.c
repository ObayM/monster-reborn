#include "../decomp.h"

GAME_FN(0x402420, THISCALL, uint32_t, sub_402420, (void *self, uint8_t flags)) {
    CALL_THIS(0x402440, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
