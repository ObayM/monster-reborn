#include "../decomp.h"

/* Calls a base initializer, then conditionally frees this; returns this. */
GAME_FN(0x456680, THISCALL, uint32_t, sub_456680, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4566a0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
