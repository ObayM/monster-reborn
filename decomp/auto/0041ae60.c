#include "../decomp.h"

/* destructor helper: runs cleanup, then optionally frees the object, returning self */
GAME_FN(0x41ae60, THISCALL, uint32_t, TextSprite_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(TextSprite_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
