#include "../decomp.h"

/* initializes the object, optionally frees it, and returns the object pointer */
GAME_FN(0x412720, THISCALL, uint32_t, sub_412720_ADDR, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4122e0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
