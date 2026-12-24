#include "../decomp.h"

/* deleting destructor-style wrapper: runs base destructor and optionally frees the object */
GAME_FN(0x44e130, THISCALL, uint32_t, sub_44e130, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x44e150, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
