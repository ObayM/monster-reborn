#include "../decomp.h"

/* calls base init; if flag bit 0 is set, releases the object; returns this */
GAME_FN(0x41cd30, THISCALL, uint32_t, sub_41cd30, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x41cbe0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
