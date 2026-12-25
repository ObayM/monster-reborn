#include "../types/audio.h"

/* True when the effect or music behind a handle is not playing. */
GAME_FN(0x5c0490, CDECLCALL, uint8_t, Audio_IsFinished, (uint32_t handle)) {
    if (Audio_IsReady == 0) {
        return 1;
    }
    uint32_t kind = handle & AUDIO_KIND_MASK;
    if (kind == AUDIO_EFFECT) {
        return CALL(Sfx_IsStopped, &handle);
    }
    if (kind == AUDIO_MUSIC) {
        return CALL(Music_IsStopped, &handle);
    }
    return 0;
}
