#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object, returns this */
GAME_FN(0x451370, THISCALL, uint32_t, sub_451370, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x451390, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
