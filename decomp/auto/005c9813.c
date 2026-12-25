#include "../decomp.h"

/* determines whether a locale string has length 3, enumerates system locales, and clears a flag */
GAME_FN(0x5c9813, CDECLCALL, uint32_t, Locale_InitSecondary, (void)) {
    Locale_CountryIsShort = (CALL(Crt_StrLen, Locale_WantedCountry) == 3);

    uint32_t result = WIN32(EnumSystemLocalesA, (uint32_t)AT_Locale_CheckSecondaryCallback, 1);

    if ((Locale_MatchState & 4) == 0) {
        Locale_MatchState = 0;
    }

    return result;
}
