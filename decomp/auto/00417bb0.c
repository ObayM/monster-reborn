#include "../decomp.h"

/* destructor-like cleanup: runs base cleanup, optionally frees the object, returns this */
GAME_FN(0x417bb0, THISCALL, uint32_t, sub_417bb0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x417bd0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
