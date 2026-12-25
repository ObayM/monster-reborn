#include "../types/font.h"

/* destructor: releases the two strings, then optionally frees the object itself */
GAME_FN(0x544a20, THISCALL, uint32_t, Font_Delete, (Font *self, uint32_t flags)) {
    CALL(Font_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)(uintptr_t)self;
}
