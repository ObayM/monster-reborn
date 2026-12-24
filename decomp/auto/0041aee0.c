#include "../decomp.h"

/* constructor: set vtable and optionally free the object */
GAME_FN(0x41aee0, THISCALL, uint32_t, sub_41aee0, (void *self, uint8_t flags)) {
    FIELD(uint32_t, self, 0x0) = 0x5da8dc;
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
