#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if flag bit 0 is set */
GAME_FN(0x44f220, THISCALL, uint32_t, SetEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(SetEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
