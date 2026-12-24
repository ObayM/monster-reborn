#include "../decomp.h"

/* scalar deleting destructor: installs vtable and optionally frees the object */
GAME_FN(0x44cf50, THISCALL, uint32_t, ScalarDeletingDtor_44cf50, (uint32_t self, uint32_t flags)) {
    *(uint32_t *)self = 0x5db258;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
