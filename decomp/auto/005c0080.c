#include "../decomp.h"

/* Initialise the file/stream system with a base directory; returns 1 on success, 0 on failure */
GAME_FN(0x5c0080, CDECLCALL, uint8_t, FileSystem_Init, (const char *path)) {
    /* the stack object's address gets stored in globals, so it must sit at the original's stack slot */
    void *guard = (void *)&ORIG_STACK(uint8_t, 0xc);
    char *buf = (char *)&ORIG_STACK(uint8_t, 0x44);
    char *base = (char *)0xa53778;
    int32_t n;
    char c;
    uint32_t r;

    CALL(sub_55de50, guard);
    if (GAME_VAR(uint8_t, 0xa53878) != 0) {
        CALL(sub_55e1e0, guard);
        return 0;
    }
    if (path == NULL) {
        CALL(sub_5c0310);
        CALL(sub_55e1e0, guard);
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
    GAME_VAR(uint8_t, 0xa53879) = 0;
    if (GAME_VAR(uint32_t, 0x5eca2c) != 0) {
        if (GAME_VAR(uint32_t, 0x5eca2c) == 2) {
            GAME_VAR(uint8_t, 0xa53879) = 1;
        }
        CALL(sub_5c0310);
        CALL(sub_55e1e0, guard);
        return 0;
    }
    WIN32_CDECL(wsprintfA, buf, (const char *)STR(0x5f0a0c, "%s%s"), base, (const char *)STR(0x5f0a14, "/Internal/"));
    if ((uint8_t)CALL(sub_5c05a0, buf) == 0) {
        CALL(sub_5c0310);
        CALL(sub_55e1e0, guard);
        return 0;
    }
    WIN32_CDECL(wsprintfA, buf, (const char *)STR(0x5f0a0c, "%s%s"), base, (const char *)STR(0x5f0a00, "/Stream/"));
    if ((uint8_t)CALL(Sound_InitPaths, buf) == 0) {
        CALL(sub_5c0310);
        CALL(sub_55e1e0, guard);
        return 0;
    }
    r = CALL(new_54a1d0, 0x38);
    if (r != 0) {
        r = CALL(sub_55de50, r);
    }
    GAME_VAR(uint32_t, 0xa5387c) = r;
    if (r == 0) {
        CALL(sub_5c0310);
        CALL(sub_55e1e0, guard);
        return 0;
    }
    CALL(sub_5c0360, 1);
    GAME_VAR(uint8_t, 0xa53878) = 1;
    CALL(sub_55e1e0, guard);
    return 1;
}
