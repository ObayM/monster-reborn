#include "../types/sound.h"

/* Stops the sound and drops its fade. */
GAME_FN(0x5c0b10, CDECLCALL, uint8_t, Sfx_StopEntry, (uint32_t **slot)) {
    uint32_t *entry = *slot;
    if (!entry) {
        return 0;
    }
    Sound *sound = (Sound *)entry[1];
    uint32_t busy = VCALL(sound, SOUND_FADE_OUT);
    uint32_t *fading = entry;
    CALL(Sfx_ClearTimers, &fading);
    return !busy;
}
