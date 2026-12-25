#include "../decomp.h"

GAME_FN(0x459790, THISCALL, uint32_t, TextLayout_Delete, (uint8_t *self, uint32_t flags)) {
    CALL(TextLayout_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
