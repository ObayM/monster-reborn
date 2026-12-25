#include "../decomp.h"

/* the deleting destructor of an audio-factory shared ref */
GAME_FN(0x4909d0, THISCALL, uint32_t, SharedRef_DeleteAudioFactory, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructAudioFactory, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
