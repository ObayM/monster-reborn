#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x44cf20, THISCALL, uint32_t, DuelField_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DuelField_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
