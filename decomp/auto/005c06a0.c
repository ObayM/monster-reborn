#include "../types/audio.h"

/* sets each entry's volume to the player volume scaled by its table row; stops at the first failure */
GAME_FN(0x5c06a0, CDECLCALL, uint32_t, Sfx_SetVolume, (int32_t *param)) {
    Sfx_Volume = *param;
    uint32_t count = CALL(Sfx_GetCount);
    if ((int32_t)count > 0) {
        int32_t i = 0;
        for (;;) {
            int32_t volume = Sfx_Volume;
            SfxEntry *entry = (SfxEntry *)Sfx_Entries + i;
            Sound *sound = entry->sound;
            uint32_t set_volume_fn = FIELD(uint32_t, sound->vtbl, 0x34);
            int32_t scaled = (int32_t)((uint32_t)volume * GAME_VAR(uint32_t, ADDR(Sfx_TableVolumes) + i * 0x10)) / 127;
            int32_t decibels = (int32_t)CALL(Audio_VolumeToDecibels, &scaled);
            uint32_t result = CALL_THIS(set_volume_fn, sound, decibels);
            if (result != 0) {
                return result & 0xffffff00u;
            }
            i++;
            count = CALL(Sfx_GetCount);
            if (i >= (int32_t)count) {
                break;
            }
        }
    }
    return (count & 0xffffff00u) | 1;
}
