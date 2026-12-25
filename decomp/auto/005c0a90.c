#include "../types/sound.h"

/* Schedules a fade for a sound entry: ticks left at +0x10, per-tick volume step at +0x14; a sound at or below -5000 is stopped instead. */
GAME_FN(0x5c0a90, CDECLCALL, uint8_t, Sfx_StartFade, (uint32_t *slot, int32_t *steps)) {
    uint32_t fade = *slot;
    int32_t n = *steps;
    if (fade == 0) {
        return 0;
    }

    Sound *sound = FIELD(Sound *, fade, 4);
    uint8_t playing = (uint8_t)VCALL(sound, SOUND_IS_PLAYING);
    if (playing != 0) {
        uint32_t left = FIELD(uint32_t, fade, 0x10);
        if (left == 0 || left >= (uint32_t)n + 1u) {
            if (n < 5) {
                n = 5;
            }
            sound = FIELD(Sound *, fade, 4);  /* read again, the call may have changed it */
            int32_t volume = (int32_t)VCALL(sound, SOUND_GET_VOLUME);
            if (volume > -5000) {
                FIELD(uint32_t, fade, 0x10) = (uint32_t)(n + 1);
                FIELD(int32_t, fade, 0x14) = (-5000 - volume) / n;
                return 1;
            }
            uint32_t local = fade;
            CALL(Sfx_StopEntry, &local);
        }
    }
    return 1;
}
