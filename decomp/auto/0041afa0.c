#include "../decomp.h"

/* scalar deleting destructor: runs the class destructor, frees the object if flags & 1, returns this */
GAME_FN(0x41afa0, THISCALL, uint32_t, sub_41afa0, (void *self, uint8_t flags)) {
    CALL_THIS(0x41afc0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
