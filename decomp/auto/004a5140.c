#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the low flag bit is set */
GAME_FN(0x4a5140, THISCALL, uint32_t, sub_4a5140, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4a5160, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
