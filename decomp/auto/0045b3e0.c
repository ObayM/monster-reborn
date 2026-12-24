#include "../decomp.h"

/* scalar deleting destructor: runs destructor, and frees the object when delete flag is set */
GAME_FN(0x45b3e0, THISCALL, uint32_t, sub_45b3e0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x45b380, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
