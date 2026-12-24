#include "../decomp.h"

/* scalar deleting destructor: installs vtable, optionally frees the object, returns this */
GAME_FN(0x40f290, THISCALL, uint32_t, ScalarDeletingDtor_40f290, (uint32_t self, uint32_t flags)) {
    FIELD(uint32_t, self, 0x0) = 0x5da568;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
