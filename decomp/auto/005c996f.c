#include "../decomp.h"

/* checks whether a locale/code page is usable; returns 0 if the lookup fails or the converted string length matches */
GAME_FN(0x5c996f, CDECLCALL, uint32_t, sub_5c996f, (int32_t param_1, int32_t param_2)) {
    uint8_t buf[0x78];
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), (uint32_t)((param_1 & 0x3ff) | 0x400), 1, (uint32_t)buf, 0x78);
    if (r == 0) {
        return 0;
    }
    int32_t v = (int32_t)CALL(HexStrToInt_5c9aed, (uint32_t)buf);
    if (param_1 != v && param_2 != 0) {
        uint32_t a = CALL(StrCountLeadingAlpha_5c9b26, GAME_VAR(uint32_t, 0xa53a48));
        uint32_t b = CALL(strlen_5c6070, GAME_VAR(uint32_t, 0xa53a48));
        if (a == b) {
            return 0;
        }
    }
    return 1;
}
