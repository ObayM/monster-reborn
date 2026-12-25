#include "../types/text_layout.h"

/* scalar deleting destructor: runs the base destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x459380, THISCALL, uint32_t, TextStyle_Delete, (TextStyle *self, uint32_t flags)) {
    CALL_THIS(0x47b8c0, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
