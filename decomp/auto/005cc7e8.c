#include "../decomp.h"

/* CRT: build the __environ array by copying strings from the raw environment block */
GAME_FN(0x5cc7e8, CDECLCALL, void, SetupEnviron_5cc7e8, (void)) {
    char *p;
    uint32_t *out;
    int count = 0;

    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL_CDECL(0x5c570f);
    }
    p = GAME_VAR(char *, 0xa53920);
    while (*p != '\0') {
        uint32_t len;
        if (*p != '=') {
            count++;
        }
        len = CALL_CDECL(0x5c6070, p);
        p = p + len + 1;
    }
    out = (uint32_t *)CALL_CDECL(0x5c5b32, (uint32_t)(count * 4 + 4));
    GAME_VAR(uint32_t *, 0xa539b0) = out;
    if (out == NULL) {
        CALL_CDECL(0x5c5f60, 9);
    }
    p = GAME_VAR(char *, 0xa53920);
    while (*p != '\0') {
        uint32_t len = CALL_CDECL(0x5c6070, p) + 1;
        if (*p != '=') {
            uint32_t m = CALL_CDECL(0x5c5b32, len);
            *out = m;
            if (m == 0) {
                CALL_CDECL(0x5c5f60, 9);
            }
            CALL_CDECL(0x5c91b0, *out, (uint32_t)p);
            out++;
        }
        p += len;
    }
    CALL_CDECL(0x5c50aa, GAME_VAR(uint32_t, 0xa53920));
    GAME_VAR(char *, 0xa53920) = NULL;
    *out = 0;
    GAME_VAR(uint32_t, 0xa59700) = 1;
}
