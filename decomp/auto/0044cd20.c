#include "../decomp.h"

/* scalar deleting destructor: installs vtable and optionally frees the object */
GAME_FN(0x44cd20, THISCALL, uint32_t, ScalarDeletingDtor_44cd20, (uint32_t *self, uint8_t flags)) {
    self[0] = 0x5db230;
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }
    return (uint32_t)self;
}
