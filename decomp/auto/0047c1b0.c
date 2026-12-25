#include "../decomp.h"

/* deleting destructor: destroys the box, frees it when asked to */
GAME_FN(0x47c1b0, THISCALL, uint32_t, JapaneseTextBox_Delete, (void *self, uint32_t flags)) {
    CALL(JapaneseTextBox_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
