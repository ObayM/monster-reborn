#include "../decomp.h"

/* scalar deleting destructor: runs cleanup, frees object when flags bit 0 set, returns this */
GAME_FN(0x547560, THISCALL, uint32_t, sub_547560, (void *self, uint32_t flags)) {
    CALL_THIS(0x55c310, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
