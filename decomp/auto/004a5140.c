#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the low flag bit is set */
GAME_FN(0x4a5140, THISCALL, uint32_t, FileFinder_Delete, (uint32_t self, uint32_t flags)) {
    CALL(FileFinder_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
