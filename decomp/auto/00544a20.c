#include "../decomp.h"

/* destroys a string-pair object, then optionally frees its storage */
GAME_FN(0x544a20, THISCALL, uint32_t, StrPair_DestroyEx, (uint32_t *self, uint32_t flags)) {
    CALL(StrPair_Destroy, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
