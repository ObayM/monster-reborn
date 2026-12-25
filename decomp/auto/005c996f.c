#include "../decomp.h"

/* checks a locale's language name against the requested language; returns 0 if the lookup fails or the name does not match */
GAME_FN(0x5c996f, CDECLCALL, uint32_t, Locale_CheckCodePage, (int32_t langId, int32_t flag)) {
    uint8_t buf[0x78];
    uint32_t found = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), (uint32_t)((langId & 0x3ff) | 0x400), 1, buf, 0x78);
    if (found == 0) {
        return 0;
    }

    int32_t name = (int32_t)CALL(String_HexToInt, buf);
    if (langId != name && flag != 0) {
        if (CALL(String_CountLeadingAlpha, Locale_WantedLanguage) == CALL(Crt_StrLen, Locale_WantedLanguage)) {
            return 0;
        }
    }
    return 1;
}
