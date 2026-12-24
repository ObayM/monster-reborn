#include "../decomp.h"

/* scalar deleting destructor: runs the base constructor/init, frees the object when the low flag bit is set */
GAME_FN(0x46c5d0, THISCALL, uint32_t, sub_46c5d0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x46c5f0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
