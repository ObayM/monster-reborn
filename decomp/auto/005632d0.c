#include "../decomp.h"

/* runs a base cleanup, then optionally frees/deletes the object and returns it */
GAME_FN(0x5632d0, THISCALL, uint32_t, sub_5632d0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x5632f0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
