#include "../decomp.h"

/* sets this object's vtable and, if the low bit of the flag is set, frees the object */
GAME_FN(0x40c2d0, THISCALL, uint32_t, sub_40c2d0, (void *self, uint32_t flags)) {
    FIELD(uint32_t, self, 0x0) = 0x5da448;
    if ((flags & 0xff) & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
