#include "../decomp.h"

/* destructor with optional deleting thunk: always runs dtor, frees when flag bit 0 set */
GAME_FN(0x412700, THISCALL, uint32_t, SharedRef_DtorFlag_412700, (void *self, uint32_t flags)) {
    CALL_THIS(0x412260, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
