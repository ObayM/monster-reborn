#include "../types/audio.h"

/* plays an effect or queues a music track, depending on the kind in the handle */
GAME_FN(0x5c03d0, CDECLCALL, uint32_t, Sound_Play, (uint32_t handle, int32_t fade_frames)) {
    if (Audio_IsReady == 0)
        return 0;
    if ((handle & AUDIO_KIND_MASK) == AUDIO_EFFECT)
        return CALL(Sfx_Play, &handle);
    if ((handle & AUDIO_KIND_MASK) != AUDIO_MUSIC)
        return 0;
    if (fade_frames < 5)
        fade_frames = 5;
    return CALL(Music_Request, &handle, &fade_frames);
}
