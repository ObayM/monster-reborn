#include "../decomp.h"

/* vector deleting destructor: initialize vtable, then free if flags bit 0 set */
GAME_FN(0x549030, THISCALL, uint32_t *, sub_549030_549030, (void *self, uint32_t flags)) {
    CALL_THIS(0x549050, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }
    return (uint32_t *)self;
}
