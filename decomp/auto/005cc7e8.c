#include "../decomp.h"

/* CRT: build the __environ array by copying strings from the raw environment block */
GAME_FN(0x5cc7e8, CDECLCALL, void, Environ_Setup, (void)) {
    char *p;
    uint32_t *out;
    int count = 0;

    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL(Crt_InitMbCp);
    }
    p = GAME_VAR(char *, ADDR(Env_RawBlock));
    while (*p != '\0') {
        uint32_t len;
        if (*p != '=') {
            count++;
        }
        len = CALL(Crt_StrLen, p);
        p = p + len + 1;
    }
    out = (uint32_t *)CALL(Crt_Malloc, (uint32_t)(count * 4 + 4));
    GAME_VAR(uint32_t *, ADDR(Env_Table)) = out;
    if (out == NULL) {
        CALL(Crt_FatalExit, 9);
    }
    p = GAME_VAR(char *, ADDR(Env_RawBlock));
    while (*p != '\0') {
        uint32_t len = CALL(Crt_StrLen, p) + 1;
        if (*p != '=') {
            uint32_t block = CALL(Crt_Malloc, len);
            *out = block;
            if (block == 0) {
                CALL(Crt_FatalExit, 9);
            }
            CALL(Crt_StrCopy, *out, (uint32_t)p);
            out++;
        }
        p += len;
    }
    CALL(Crt_Free, Env_RawBlock);
    GAME_VAR(char *, ADDR(Env_RawBlock)) = NULL;
    *out = 0;
    GAME_VAR(uint32_t, 0xa59700) = 1;
}
