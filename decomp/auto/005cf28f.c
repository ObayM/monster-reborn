#include "../decomp.h"

/* CRT __crtGetLocaleInfoA: GetLocaleInfoA with a W-API fallback converted via WideCharToMultiByte */
GAME_FN(0x5cf28f, CDECLCALL, int32_t, Locale_GetInfoA, (uint32_t lcid, uint32_t lctype, char *buf, int32_t cch, uint32_t codepage)) {
    int32_t mode = GAME_VAR(int32_t, 0xa53ca4);
    if (mode == 0) {
        if (WIN32(GetLocaleInfoW, 0, 1, 0, 0) != 0) {
            mode = 1;
        } else {
            if (WIN32(GetLocaleInfoA, 0, 1, 0, 0) == 0)
                return 0;
            mode = 2;
        }
        GAME_VAR(int32_t, 0xa53ca4) = mode;
    }
    if (mode == 2)
        return (int32_t)WIN32(GetLocaleInfoA, lcid, lctype, buf, cch);
    if (mode != 1)
        return 0;
    if (codepage == 0)
        codepage = Locale_CodePage;
    int32_t count = (int32_t)WIN32(GetLocaleInfoW, lcid, lctype, 0, 0);
    if (count == 0)
        return 0;
    uint16_t *wbuf = (uint16_t *)__builtin_alloca((size_t)((count * 2 + 3) & ~3u));
    if (wbuf == NULL)
        return 0;
    if (WIN32(GetLocaleInfoW, lcid, lctype, wbuf, count) == 0)
        return 0;
    if (cch == 0)
        buf = NULL;
    return (int32_t)WIN32(WideCharToMultiByte, codepage, 0x220, wbuf, -1, buf, cch, 0, 0);
}
