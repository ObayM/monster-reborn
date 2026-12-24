#include "../decomp.h"

/* scalar deleting destructor: runs base cleanup, then frees `self` when the delete flag is set */
GAME_FN(0x44e110, THISCALL, uint32_t, sub_44e110, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x44e090, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
