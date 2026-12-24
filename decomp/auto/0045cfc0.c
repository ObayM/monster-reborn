#include "../decomp.h"

/* deleting destructor: runs the destructor body, frees the object when flag bit 0 is set, returns this */
GAME_FN(0x45cfc0, THISCALL, uint32_t, Object_Delete_45cfc0, (uint32_t *self, uint8_t flags)) {
    CALL_THIS(0x45cfe0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
