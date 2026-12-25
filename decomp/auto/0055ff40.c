#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if bit 0 of flags is set */
GAME_FN(0x55ff40, THISCALL, uint32_t, SoundList_Delete, (uint32_t self, uint32_t flags)) {
    CALL(SoundList_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
