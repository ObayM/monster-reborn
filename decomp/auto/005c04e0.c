#include "../types/audio.h"

/* Milliseconds, -1 when the handle is not an effect. */
GAME_FN(0x5c04e0, CDECLCALL, uint32_t, Audio_GetEffectLength, (uint32_t handle)) {
    if (Audio_IsReady == 0) {
        return 0xffffffffu;
    }
    if ((handle & AUDIO_KIND_MASK) != AUDIO_EFFECT) {
        return 0xffffffffu;
    }
    return CALL(Sfx_GetLength, &handle);
}
