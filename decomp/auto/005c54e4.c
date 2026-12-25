#include "../decomp.h"

/* CRT helper: resolves a code page selector (-2 OEM, -3 ANSI, -4 locale default) and sets the "user default" flag */
GAME_FN(0x5c54e4, CDECLCALL, int32_t, CRT_GetCodePage, (int32_t cp)) {
    uint32_t *isUserDefault = &GAME_VAR(uint32_t, 0xa5391c);

    *isUserDefault = 0;
    if (cp == -2) {
        *isUserDefault = 1;
        return (int32_t)WIN32(GetOEMCP);
    }
    if (cp == -3) {
        *isUserDefault = 1;
        return (int32_t)WIN32(GetACP);
    }
    if (cp == -4) {
        cp = Locale_CodePage;
        *isUserDefault = 1;
    }
    return cp;
}
