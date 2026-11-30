#include "../decomp.h"

/* CRT __crtGetLocaleInfoA: GetLocaleInfoA with a W-API fallback converted via WideCharToMultiByte */
GAME_FN(0x5cf28f, CDECLCALL, int32_t, crtGetLocaleInfoA_5cf28f, (uint32_t lcid, uint32_t lctype, char *buf, int32_t cch, uint32_t codepage)) {
    int32_t mode = GAME_VAR(int32_t, 0xa53ca4);
    if (mode == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da0a8), 0, 1, 0, 0) != 0) {
            mode = 1;
        } else {
            if (CALL_STD(GAME_VAR(uint32_t, 0x5da108), 0, 1, 0, 0) == 0)
                return 0;
            mode = 2;
        }
        GAME_VAR(int32_t, 0xa53ca4) = mode;
    }
    if (mode == 2) {
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da108), lcid, lctype, buf, cch);
    }
    if (mode == 1) {
        int32_t n;
        void *wbuf;
        if (codepage == 0)
            codepage = GAME_VAR(uint32_t, 0xa539ec);
        n = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da0a8), lcid, lctype, 0, 0);
        if (n == 0)
            return 0;
        wbuf = __builtin_alloca((size_t)(((uint32_t)n * 2 + 3) & ~3u));
        if (wbuf == NULL)
            return 0;
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da0a8), lcid, lctype, wbuf, n) == 0)
            return 0;
        if (cch == 0)
            buf = NULL;
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codepage, 0x220, wbuf, -1, buf, cch, 0, 0);
    }
    return 0;
}
