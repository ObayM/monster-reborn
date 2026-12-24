#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free the object if flag bit 0 is set */
GAME_FN(0x44ce30, THISCALL, uint32_t, sub_44ce30, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x44ce50, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
