#include "../decomp.h"

/* deleting destructor: run destructor, optionally free, return this */
GAME_FN(0x441940, THISCALL, uint32_t, sub_441940, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x441960, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
