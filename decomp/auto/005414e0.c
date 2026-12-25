#include "../decomp.h"

/* trims/normalizes the global path string (0x5f6db0): strips a leading quote, then appends a trailing backslash if missing */
GAME_FN(0x5414e0, CDECLCALL, void, Path_NormalizeGlobal, (uint32_t param)) {
    uint32_t S = 0x5f6db0;
    char *p;
    char *e;
    uint32_t found;

    if (FIELD(uint32_t, param, 8) == 0) {
        return;
    }
    CALL(String_AssignSub, S, param, 0, GAME_VAR(uint32_t, String_NoPosition));

    p = GAME_VAR(char *, 0x5f6db4);
    if (p == 0) {
        e = (char *)String_Empty;
    } else {
        if (p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
            CALL(StrBuf_Reserve, S, GAME_VAR(uint32_t, 0x5f6db8), 0);
        }
        p = GAME_VAR(char *, 0x5f6db4);
        if (p) {
            p[-1] = (char)0xff;
        }
        e = GAME_VAR(char *, 0x5f6db4);
    }

    if (*e == '"') {
        p = GAME_VAR(char *, 0x5f6db4);
        if (p != 0 && p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
            const char *q = p;
            uint32_t n = 0;
            CALL(RefString_Release, S, 1);
            while (q[n] != 0) n++;
            CALL(String_AssignN, S, p, n);
        }
        p = GAME_VAR(char *, 0x5f6db4);
        if (GAME_VAR(uint32_t, 0x5f6db8) != 0) {
            uint32_t len = GAME_VAR(uint32_t, 0x5f6db8);
            uint32_t ns;
            CALL(memmove_5c38c0, p, p + 1, len - 1);
            ns = GAME_VAR(uint32_t, 0x5f6db8) - 1;
            if ((uint8_t)CALL(StrBuf_Reserve, S, ns, 0) != 0) {
                p = GAME_VAR(char *, 0x5f6db4);
                GAME_VAR(uint32_t, 0x5f6db8) = ns;
                p[ns] = 0;
            }
        }
        {
            uint32_t buf = (param & ~0xffu) | 0x2e;
            found = CALL(String_Find, S, &buf, 0, 1);
        }
    } else {
        found = GAME_VAR(uint32_t, String_NoPosition);
    }

    if (found != GAME_VAR(uint32_t, String_NoPosition)) {
        CALL(Path_StripFileName, S);
        return;
    }

    p = GAME_VAR(char *, 0x5f6db4);
    if (p) {
        if (p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
            CALL(StrBuf_Reserve, S, GAME_VAR(uint32_t, 0x5f6db8), 0);
        }
        p = GAME_VAR(char *, 0x5f6db4);
        if (p) {
            p[-1] = (char)0xff;
            p = GAME_VAR(char *, 0x5f6db4);
        }
    }
    {
        uint32_t len = GAME_VAR(uint32_t, 0x5f6db8);
        char *end = p ? p + len : (char *)0;
        char c = end[-1];
        uint32_t ns;
        if (c == '\\' || c == '/') {
            return;
        }
        if (GAME_VAR(uint32_t, String_NoPosition) - len < 2) {
            CALL(Xlen_5c1ad6);
            len = GAME_VAR(uint32_t, 0x5f6db8);
        }
        ns = len + 1;
        if ((uint8_t)CALL(StrBuf_Reserve, S, ns, 0) != 0) {
            p = GAME_VAR(char *, 0x5f6db4);
            *(p + GAME_VAR(uint32_t, 0x5f6db8)) = '\\';
            p = GAME_VAR(char *, 0x5f6db4);
            GAME_VAR(uint32_t, 0x5f6db8) = ns;
            p[ns] = 0;
        }
    }
}
