#include "../decomp.h"

/* destructor: runs base dtor, sets vtable at +0x6c, optionally deletes self */
GAME_FN(0x490760, THISCALL, uint32_t, sub_490760_490760, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x490790, self);
    FIELD(uint32_t, self, 0x6c) = 0x5dbed0;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
