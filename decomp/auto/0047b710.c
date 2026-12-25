#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x47b710, THISCALL, uint32_t, TextBox_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TextBox_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
