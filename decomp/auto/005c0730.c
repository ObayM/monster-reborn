#include "../types/audio.h"

/* picks the entry of an effect handle, fades out or stops it, and starts the sound at the table's volume */
GAME_FN(0x5c0730, CDECLCALL, uint32_t, Sfx_Play, (uint32_t handle)) {
    uint32_t slot = handle;     /* the handle, then an entry or a volume where a call needs its address */
    int32_t index = (int32_t)CALL(Sfx_GetIndex, slot);
    SfxEntry *best = NULL;
    if (index < 0)
        return 0;
    SfxEntry *entry = (SfxEntry *)(Sfx_Entries + (uint32_t)index * sizeof(SfxEntry));

    /* there is only one copy of every effect */
    SfxEntry *copy = entry;
    for (int32_t i = 0; i < 1; i++, copy++) {
        if (copy->cooldown != 0)
            return 0;
    }

    uint8_t found_free = 0;
    copy = entry;
    for (int32_t i = 0; i < 1; i++, copy++) {
        Sound *sound = copy->sound;
        if ((uint8_t)VCALL(sound, SOUND_IS_PLAYING) == 0) {
            best = copy;
            found_free = 1;
            break;
        }
        uint32_t fade = copy->fade_frames;
        if (fade == 0 || fade > 5) {
            if (best != NULL) {
                int32_t position = (int32_t)CALL(Sound_GetPlayPosition, copy->sound);
                if (position == -1)
                    return 0;
                int32_t best_position = (int32_t)CALL(Sound_GetPlayPosition, best->sound);
                if (position >= best_position)
                    continue;
            }
            best = copy;
        }
    }

    if (found_free != 0) {
        slot = (uint32_t)entry;
        CALL(Sfx_FadeOutEntry, &slot, ADDR(Sfx_CutFadeFrames));
    } else {
        slot = (uint32_t)entry;
        CALL(Sfx_StopEntry, &slot);
    }

    Sound *sound = best->sound;
    if (sound == NULL)
        return 0;
    if (best->cooldown != 0)
        return 0;
    best->cooldown = 5;
    best->fade_frames = 0;

    uint32_t *methods = FIELD(uint32_t *, sound, 0);
    slot = (uint32_t)(((int32_t)Sfx_Volume * GAME_VAR(int32_t, ADDR(Sfx_TableVolumes) + (uint32_t)index * 16)) / 0x7f);
    uint32_t decibels = CALL(Audio_VolumeToDecibels, &slot);
    if (CALL_THIS(methods[SOUND_SET_VOLUME / 4], sound, decibels) != 0)
        return 0;
    if (VCALL(sound, SOUND_PLAY_FROM_START) != 0)
        return 0;

    methods = FIELD(uint32_t *, sound, 0);
    slot = (uint32_t)(((int32_t)Sfx_Volume * GAME_VAR(int32_t, ADDR(Sfx_TableVolumes) + (uint32_t)index * 16)) / 0x7f);
    decibels = CALL(Audio_VolumeToDecibels, &slot);
    return CALL_THIS(methods[SOUND_SET_VOLUME / 4], sound, decibels) != 0 ? 0 : (uint32_t)best;
}
