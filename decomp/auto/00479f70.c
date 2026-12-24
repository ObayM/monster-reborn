#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor, then frees if the delete flag is set */
GAME_FN(0x479f70, THISCALL, uint32_t, sub_479f70, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4486a0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
