#include "../decomp.h"

/* deleting destructor: runs the destructor and optionally frees the object */
GAME_FN(0x458330, THISCALL, uint32_t, sub_458330, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x458350, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
