#include "../decomp.h"

/* scalar deleting destructor: runs the class destructor, then frees the object if the low flag bit is set */
GAME_FN(0x495260, THISCALL, uint32_t, SharedRef_DeleteMusicData, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructMusicData, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
