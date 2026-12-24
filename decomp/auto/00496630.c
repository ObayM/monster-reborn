#include "../decomp.h"

/* destructor-style cleanup: run base cleanup, optionally free the object, and return it */
GAME_FN(0x496630, THISCALL, uint32_t, sub_496630, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x496650, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
