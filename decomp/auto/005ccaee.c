#include "../decomp.h"

/* CRT helper: returns a malloc'd ANSI copy of the process environment block (double-NUL terminated) */
GAME_FN(0x5ccaee, CDECLCALL, char *, GetEnvironmentStringsA_Copy, (void)) {
    uint32_t state = GAME_VAR(uint32_t, 0xa53c64);
    uint16_t *wide = 0;
    char *narrow = 0;

    if (state == 0) {
        wide = (uint16_t *)WIN32(GetEnvironmentStringsW);
        if (wide != 0) {
            GAME_VAR(uint32_t, 0xa53c64) = 1;
            goto from_wide;
        }
        narrow = (char *)WIN32(GetEnvironmentStrings);
        if (narrow == 0) return 0;
        GAME_VAR(uint32_t, 0xa53c64) = 2;
        goto from_narrow;
    }
    if (state == 1) goto from_wide;
    if (state == 2) goto from_narrow;
    return 0;

from_wide:
    {
        uint16_t *scan;
        int32_t len;
        uint32_t size;
        char *result;
        if (wide == 0) {
            wide = (uint16_t *)WIN32(GetEnvironmentStringsW);
            if (wide == 0) return 0;
        }
        scan = wide;
        if (*wide != 0) {
            for (;;) {
                scan++;
                if (*scan != 0) continue;
                scan++;
                if (*scan != 0) continue;
                break;
            }
        }
        len = (int32_t)(((int32_t)((char *)scan - (char *)wide)) >> 1) + 1;
        size = WIN32(WideCharToMultiByte, 0, 0, wide, len, 0, 0, 0, 0);
        result = 0;
        if (size != 0) {
            char *buf = (char *)CALL(Crt_Malloc, size);
            if (buf != 0) {
                uint32_t written = WIN32(WideCharToMultiByte, 0, 0, wide, len, buf, size, 0, 0);
                result = buf;
                if (written == 0) {
                    CALL(Crt_Free, buf);
                    result = 0;
                }
            }
        }
        WIN32(FreeEnvironmentStringsW, wide);
        return result;
    }

from_narrow:
    {
        char *scan;
        uint32_t size;
        char *result;
        if (narrow == 0) {
            narrow = (char *)WIN32(GetEnvironmentStrings);
            if (narrow == 0) return 0;
        }
        scan = narrow;
        if (*narrow != 0) {
            for (;;) {
                scan++;
                if (*scan != 0) continue;
                scan++;
                if (*scan != 0) continue;
                break;
            }
        }
        size = (uint32_t)(scan - narrow) + 1;
        result = (char *)CALL(Crt_Malloc, size);
        if (result != 0) {
            CALL(Memory_MoveBlock, result, narrow, size);
        }
        WIN32(FreeEnvironmentStringsA, narrow);
        return result;
    }
}
