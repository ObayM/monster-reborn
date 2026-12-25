#include "../decomp.h"

/* destructor-style function: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x47c070, THISCALL, uint32_t, JapaneseText_Delete, (void *self, uint32_t flags)) {
    CALL(JapaneseText_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
