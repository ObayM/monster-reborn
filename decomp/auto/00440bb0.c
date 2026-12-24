#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, then frees the object if the low bit of the flag is set */
GAME_FN(0x440bb0, THISCALL, uint32_t, sub_440bb0, (void *self, uint32_t flags)) {
    CALL_THIS(0x440bd0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
