#include "../decomp.h"

/* Takes the game's folder; loads the effects and the music names. */
GAME_FN(0x5c0080, CDECLCALL, uint8_t, Audio_Init, (const char *path)) {
    /* the stack object's address gets stored in globals, so it must sit at the original's stack slot */
    void *guard = (void *)&ORIG_STACK(uint8_t, 0xc);
    char *buf = (char *)&ORIG_STACK(uint8_t, 0x44);
    char *base = (char *)ADDR(Audio_BaseFolder);
    int32_t n;
    char c;
    uint32_t r;

    CALL(Sound_Construct, guard);
    if (Audio_IsReady != 0) {
        CALL(Sound_Destruct, guard);
        return 0;
    }
    if (path == NULL) {
        CALL(Audio_Shutdown);
        CALL(Sound_Destruct, guard);
        return 0;
    }
    WIN32(lstrcpyA, base, path);
    n = 1;
    c = base[0];
    while (c != 0) {
        c = base[n];
        n++;
    }
    c = base[n - 2];
    n -= 2;
    if (c == '/' || c == '\\') {
        base[n] = 0;
    }
    Audio_IsDeviceMissing = 0;
    if (DirectSound_InitError != 0) {
        if (DirectSound_InitError == 2) {
            Audio_IsDeviceMissing = 1;
        }
        CALL(Audio_Shutdown);
        CALL(Sound_Destruct, guard);
        return 0;
    }
    WIN32_CDECL(wsprintfA, buf, (const char *)STR(0x5f0a0c, "%s%s"), base, (const char *)STR(0x5f0a14, "/Internal/"));
    if ((uint8_t)CALL(Sfx_Init, buf) == 0) {
        CALL(Audio_Shutdown);
        CALL(Sound_Destruct, guard);
        return 0;
    }
    WIN32_CDECL(wsprintfA, buf, (const char *)STR(0x5f0a0c, "%s%s"), base, (const char *)STR(0x5f0a00, "/Stream/"));
    if ((uint8_t)CALL(Music_Init, buf) == 0) {
        CALL(Audio_Shutdown);
        CALL(Sound_Destruct, guard);
        return 0;
    }
    r = CALL(Mem_Alloc, 0x38);
    if (r != 0) {
        r = CALL(Sound_Construct, r);
    }
    Audio_SpareSound = r;
    if (r == 0) {
        CALL(Audio_Shutdown);
        CALL(Sound_Destruct, guard);
        return 0;
    }
    CALL(Music_SetAudible, 1);
    Audio_IsReady = 1;
    CALL(Sound_Destruct, guard);
    return 1;
}
