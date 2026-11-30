#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if the low bit of flags is set */
GAME_FN(0x477d50, THISCALL, uint32_t, sub_477d50_477d50, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4778e0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
