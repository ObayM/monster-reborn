#include "../decomp.h"

/* scalar deleting destructor: run the destructor, then free the object if flag bit 0 is set */
GAME_FN(0x479ad0, THISCALL, uint32_t, sub_479ad0, (void *self, uint32_t flags)) {
    CALL_THIS(0x4105c0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
