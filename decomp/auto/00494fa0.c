#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x494fa0, THISCALL, uint32_t, MusicPlayer_Delete, (uint32_t self, uint32_t flags)) {
    CALL(MusicPlayer_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
