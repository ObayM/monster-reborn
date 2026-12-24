#include "../decomp.h"

/* scalar deleting destructor: run destructor, free if flag bit 0 set, return this */
GAME_FN(0x41b060, THISCALL, uint32_t, ScalarDeletingDtor_41b060, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x41b080, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
