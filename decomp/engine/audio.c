/* Sound front end: init, volume, play by handle */
#include "../types/audio.h"

GAME_EMPTY_INIT(0x5c0010, Audio_StaticInit1)
GAME_EMPTY_INIT(0x5c0040, Audio_StaticInit2)

static inline uint8_t Audio_InitFailed(Sound *sound) {
    CALL(Audio_Shutdown);
    CALL(Sound_Destruct, sound);
    return 0;
}

/* Takes the game's folder; loads the effects and the music names. */
GAME_FN(0x5c0080, CDECLCALL, uint8_t, Audio_Init, (const char *path)) {
    /* the stack object's address gets stored in globals, so it must sit at the original's stack slot */
    Sound *sound = (Sound *)&ORIG_STACK(uint8_t, 0xc);
    char *file = (char *)&ORIG_STACK(uint8_t, 0x44);
    char *base = (char *)ADDR(Audio_BaseFolder);

    CALL(Sound_Construct, sound);
    if (Audio_IsReady != 0) {
        CALL(Sound_Destruct, sound);
        return 0;
    }
    if (path == NULL)
        return Audio_InitFailed(sound);
    WIN32(lstrcpyA, base, path);

    /* cut off a slash at the end */
    int32_t last = 1;
    char c = base[0];
    while (c != 0) {
        c = base[last];
        last++;
    }
    c = base[last - 2];
    last -= 2;
    if (c == '/' || c == '\\')
        base[last] = 0;

    Audio_IsDeviceMissing = 0;
    if (DirectSound_InitError != 0) {
        if (DirectSound_InitError == 2)
            Audio_IsDeviceMissing = 1;
        return Audio_InitFailed(sound);
    }
    WIN32_CDECL(wsprintfA, file, (const char *)STR(0x5f0a0c, "%s%s"), base, (const char *)STR(0x5f0a14, "/Internal/"));
    if ((uint8_t)CALL(Sfx_Init, file) == 0)
        return Audio_InitFailed(sound);
    WIN32_CDECL(wsprintfA, file, (const char *)STR(0x5f0a0c, "%s%s"), base, (const char *)STR(0x5f0a00, "/Stream/"));
    if ((uint8_t)CALL(Music_Init, file) == 0)
        return Audio_InitFailed(sound);
    uint32_t spare = CALL(Mem_Alloc, sizeof(Sound));
    if (spare != 0)
        spare = CALL(Sound_Construct, spare);
    Audio_SpareSound = spare;
    if (spare == 0)
        return Audio_InitFailed(sound);
    CALL(Music_SetAudible, 1);
    Audio_IsReady = 1;
    CALL(Sound_Destruct, sound);
    return 1;
}

/* releases the global spare Sound (deleting destructor), runs two cleanup calls, clears the flag byte */
GAME_FN(0x5c0310, CDECLCALL, uint8_t, Audio_Shutdown, (void)) {
    Sound *sound = GAME_VAR(Sound *, ADDR(Audio_SpareSound));
    if (sound != NULL) {
        VCALL(sound, SOUND_DELETE, 1);
        GAME_VAR(Sound *, ADDR(Audio_SpareSound)) = NULL;
    }
    CALL(Sfx_Shutdown);
    CALL(Music_Shutdown);
    Audio_IsReady = 0;
    return 1;
}

/* Run every frame to carry on effect and music fades. */
GAME_FN(0x5c0340, CDECLCALL, uint8_t, Audio_UpdateFades, (void)) {
    if (!Audio_IsReady) return 0;
    CALL(Sfx_UpdateFades);
    CALL(Music_UpdateFade);
    return 1;
}

/* False silences the music without stopping it. */
GAME_FN(0x5c0360, CDECLCALL, uint32_t, Music_SetAudible, (uint32_t audible)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    uint32_t volume = (audible & 0xff) != 0 ? 0x7f : 0;
    CALL(Music_SetAudibleVolume, &volume);
    return 1;
}

/* Sets effect and music volume from a step of 0 to 15. */
GAME_FN(0x5c0390, CDECLCALL, uint8_t, Audio_SetVolumeStep, (uint32_t step)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    if ((uint8_t)step > 0xf) {
        return 0;
    }
    uint32_t volume = Audio_VolumeSteps[step & 0xff];
    CALL(Sfx_SetVolume, &volume);
    CALL(Audio_SetMusicVolume, &volume);
    return 1;
}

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

/* Takes the fade length in frames. */
GAME_FN(0x5c0430, CDECLCALL, uint8_t, Audio_FadeOutEffects, (uint32_t frames)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    CALL(Music_FadeOutEffectGroup, &frames);
    CALL(Sfx_FadeOutEffectGroup, &frames);
    return 1;
}

/* Takes the fade length in frames. */
GAME_FN(0x5c0460, CDECLCALL, uint8_t, Audio_FadeOutMusic, (uint32_t frames)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    CALL(Music_FadeOutMusicGroup, &frames);
    CALL(Sfx_FadeOutMusicGroup, &frames);
    return 1;
}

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

GAME_EMPTY_INIT(0x5c0510, Sfx_StaticInit1)
