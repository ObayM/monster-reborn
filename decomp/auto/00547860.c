#include "../decomp.h"

/* scalar deleting destructor: runs destructor then frees if flag bit 0 set */
GAME_FN(0x547860, THISCALL, uint32_t, sub_547860, (void *self, uint32_t flags)) {
    CALL_THIS(0x547880, self);
    if (flags & 1)
        CALL_CDECL(0x54a2d0, self);
    return (uint32_t)self;
}
