#include "../decomp.h"

/* works out how long the primary language block is, then has EnumSystemLocales look for a matching locale */
GAME_FN(0x5c9700, CDECLCALL, void, Locale_InitPrimary, (void)) {
    uint32_t length = CALL(Crt_StrLen, Locale_WantedLanguage);
    if (length == 3) {
        Locale_LanguageIsShort = 1;
        Locale_PrimaryLength = 2;
    } else {
        Locale_LanguageIsShort = 0;
        Locale_PrimaryLength = CALL(String_CountLeadingAlpha, Locale_WantedLanguage);
    }
    WIN32(EnumSystemLocalesA, AT_Locale_CheckPrimaryCallback, 1);
    if ((GAME_VAR(uint8_t, ADDR(Locale_MatchState)) & 4) == 0) {
        Locale_MatchState = 0;
    }
}
