#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it if the delete flag is set */
GAME_FN(0x415f10, THISCALL, uint32_t, sub_415f10, (void *self, uint32_t flags)) {
    CALL_THIS(0x415f30, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
