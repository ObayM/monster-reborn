#include "../decomp.h"

/* fills the locale globals from the wanted language and country, then keeps the flag set only
 * if the locale enumerator matched everything */
GAME_FN(0x5c9475, CDECLCALL, void, Locale_InitGlobals, (void)) {
    uint32_t len = CALL(Crt_StrLen, Locale_WantedLanguage);
    Locale_LanguageIsShort = (len == 3);

    len = CALL(Crt_StrLen, Locale_WantedCountry);
    GAME_VAR(uint32_t, 0xa53a38) = 0;
    Locale_CountryIsShort = (len == 3);

    if (Locale_LanguageIsShort != 0)
        Locale_PrimaryLength = 2;
    else
        Locale_PrimaryLength = CALL(String_CountLeadingAlpha, Locale_WantedLanguage);

    WIN32(EnumSystemLocalesA, AT_Locale_CheckLocale, 1);

    uint32_t match = Locale_MatchState;
    if ((match & 0x100) == 0 || (match & 0x200) == 0 || (match & 7) == 0)
        Locale_MatchState = 0;
}
