#include "../types/sound.h"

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
