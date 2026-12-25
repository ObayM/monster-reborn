#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x4a9d90, THISCALL, uint32_t, Surface_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Surface_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
