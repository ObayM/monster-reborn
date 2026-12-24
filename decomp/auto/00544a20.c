#include "../decomp.h"

/* destroys a string-pair object, then optionally frees its storage */
GAME_FN(0x544a20, THISCALL, uint32_t, StrPair_DestroyEx_544a20, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x544a40, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
