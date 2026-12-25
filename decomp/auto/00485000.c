#include "../decomp.h"

/* scalar deleting destructor: run the destructor body, then free this when bit 0 of flags is set */
GAME_FN(0x485000, THISCALL, uint32_t, VolumeSlider_Delete, (void *self, uint32_t flags)) {
    CALL(VolumeSlider_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
