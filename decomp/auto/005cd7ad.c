#include "../decomp.h"

/* the C library's wctomb */
GAME_FN(0x5cd7ad, CDECLCALL, int, CRT_WctombImpl, (char *out, uint16_t ch)) {
    if (!out) return 0;
    if (!Locale_CtypeId) {
        if (ch <= 0xff) {
            *out = (char)ch;
            return 1;
        }
    } else {
        uint32_t used_default = 0;
        int size = WIN32(WideCharToMultiByte, Locale_CodePage, 0x220, &ch, 1,
                            out, GAME_VAR(uint32_t, ADDR(Locale_MaxCharBytes)), 0, &used_default);
        if (size && !used_default) return size;
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 42;   /* EILSEQ */
    return -1;
}
