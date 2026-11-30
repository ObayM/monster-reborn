#include "../decomp.h"

/* CRT helper: returns a malloc'd ANSI copy of the process environment block (double-NUL terminated) */
GAME_FN(0x5ccaee, CDECLCALL, char *, GetEnvironmentStringsA_Copy_5ccaee, (void)) {
    uint32_t state = GAME_VAR(uint32_t, 0xa53c64);
    uint16_t *w = 0;
    char *n = 0;

    if (state == 0) {
        w = (uint16_t *)CALL_STD(GAME_VAR(uint32_t, 0x5da0bc));
        if (w != 0) {
            GAME_VAR(uint32_t, 0xa53c64) = 1;
            goto wide;
        }
        n = (char *)CALL_STD(GAME_VAR(uint32_t, 0x5da0c0));
        if (n == 0) return 0;
        GAME_VAR(uint32_t, 0xa53c64) = 2;
        goto narrow;
    }
    if (state == 1) goto wide;
    if (state == 2) goto narrow;
    return 0;

wide:
    {
        uint16_t *p;
        int32_t len;
        uint32_t size;
        char *res;
        if (w == 0) {
            w = (uint16_t *)CALL_STD(GAME_VAR(uint32_t, 0x5da0bc));
            if (w == 0) return 0;
        }
        p = w;
        if (*w != 0) {
            for (;;) {
                p++;
                if (*p != 0) continue;
                p++;
                if (*p != 0) continue;
                break;
            }
        }
        len = (int32_t)(((int32_t)((char *)p - (char *)w)) >> 1) + 1;
        size = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), 0, 0, w, len, 0, 0, 0, 0);
        res = 0;
        if (size != 0) {
            char *buf = (char *)CALL_CDECL(0x5c5b32, size);
            if (buf != 0) {
                uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), 0, 0, w, len, buf, size, 0, 0);
                res = buf;
                if (r == 0) {
                    CALL_CDECL(0x5c50aa, buf);
                    res = 0;
                }
            }
        }
        CALL_STD(GAME_VAR(uint32_t, 0x5da0c4), w);
        return res;
    }

narrow:
    {
        char *p;
        uint32_t size;
        char *res;
        if (n == 0) {
            n = (char *)CALL_STD(GAME_VAR(uint32_t, 0x5da0c0));
            if (n == 0) return 0;
        }
        p = n;
        if (*n != 0) {
            for (;;) {
                p++;
                if (*p != 0) continue;
                p++;
                if (*p != 0) continue;
                break;
            }
        }
        size = (uint32_t)(p - n) + 1;
        res = (char *)CALL_CDECL(0x5c5b32, size);
        if (res != 0) {
            CALL_CDECL(0x5c6110, res, n, size);
        }
        CALL_STD(GAME_VAR(uint32_t, 0x5da0c8), n);
        return res;
    }
}
