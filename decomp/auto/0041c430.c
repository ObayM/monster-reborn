#include "../decomp.h"

/* scalar deleting destructor: run destructor, free if flag bit 0 set, return this */
GAME_FN(0x41c430, THISCALL, uint32_t, ScalarDelete_41c430, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x41c4d0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
