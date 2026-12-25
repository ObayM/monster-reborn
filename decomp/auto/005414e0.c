#include "../decomp.h"

/* trims/normalizes the global path string (Path_CurrentDir): strips a leading quote, then appends a trailing backslash if missing */
GAME_FN(0x5414e0, CDECLCALL, void, Path_SetCurrentDir, (uint32_t param)) {
    uint32_t S = ADDR(Path_CurrentDir);
    char *p;
    char *e;
    uint32_t found;

    if (FIELD(uint32_t, param, 8) == 0) {
        return;
    }
    CALL(String_AssignSub, S, param, 0, String_NoPosition);

    p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
    if (p == 0) {
        e = (char *)ADDR(String_Empty);
    } else {
        if (p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
            CALL(String_Reserve, S, Path_CurrentDirLength, 0);
        }
        p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
        if (p) {
            p[-1] = (char)0xff;
        }
        e = GAME_VAR(char *, ADDR(Path_CurrentDirText));
    }

    if (*e == '"') {
        p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
        if (p != 0 && p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
            const char *q = p;
            uint32_t n = 0;
            CALL(String_Tidy, S, 1);
            while (q[n] != 0) n++;
            CALL(String_AssignN, S, p, n);
        }
        p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
        if (Path_CurrentDirLength != 0) {
            uint32_t len = Path_CurrentDirLength;
            uint32_t ns;
            CALL(Mem_MoveBytes, p, p + 1, len - 1);
            ns = Path_CurrentDirLength - 1;
            if ((uint8_t)CALL(String_Reserve, S, ns, 0) != 0) {
                p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
                Path_CurrentDirLength = ns;
                p[ns] = 0;
            }
        }
        {
            uint32_t buf = (param & ~0xffu) | 0x2e;
            found = CALL(String_Find, S, &buf, 0, 1);
        }
    } else {
        found = String_NoPosition;
    }

    if (found != String_NoPosition) {
        CALL(Path_StripFileName, S);
        return;
    }

    p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
    if (p) {
        if (p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
            CALL(String_Reserve, S, Path_CurrentDirLength, 0);
        }
        p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
        if (p) {
            p[-1] = (char)0xff;
            p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
        }
    }
    {
        uint32_t len = Path_CurrentDirLength;
        char *end = p ? p + len : (char *)0;
        char c = end[-1];
        uint32_t ns;
        if (c == '\\' || c == '/') {
            return;
        }
        if (String_NoPosition - len < 2) {
            CALL(String_ThrowLengthError);
            len = Path_CurrentDirLength;
        }
        ns = len + 1;
        if ((uint8_t)CALL(String_Reserve, S, ns, 0) != 0) {
            p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
            *(p + Path_CurrentDirLength) = '\\';
            p = GAME_VAR(char *, ADDR(Path_CurrentDirText));
            Path_CurrentDirLength = ns;
            p[ns] = 0;
        }
    }
}
