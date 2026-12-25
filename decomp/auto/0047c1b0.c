#include "../decomp.h"

/* initializes an object and, if the low flag bit is set, destroys/frees it; returns the object pointer */
GAME_FN(0x47c1b0, THISCALL, uint32_t, JapaneseTextBox_Delete, (void *self, uint32_t flags)) {
    CALL(JapaneseTextBox_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return (uint32_t)self;
}
