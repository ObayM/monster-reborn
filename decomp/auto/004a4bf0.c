#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object when the low flag bit is set, returns this */
GAME_FN(0x4a4bf0, THISCALL, uint32_t, sub_4a4bf0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4a4c10, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
