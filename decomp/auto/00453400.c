#include "../decomp.h"

/* scalar deleting destructor: run destructor body, free if flag bit 0 set, return this */
GAME_FN(0x453400, THISCALL, uint32_t, sub_453400, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x453420, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
