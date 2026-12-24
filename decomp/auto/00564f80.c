#include "../decomp.h"

/* scalar deleting destructor: construct/reset via Ctor_564fa0, then free when flag bit 0 is set */
GAME_FN(0x564f80, THISCALL, uint32_t, Destroyer_564f80, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x564fa0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
