#include "../decomp.h"

/* determines whether a locale string has length 3, enumerates system locales, and clears a flag */
GAME_FN(0x5c9813, CDECLCALL, uint32_t, Locale_InitSecondary, (void)) {
    uint32_t len = CALL(Crt_StrLen, Locale_WantedCountry);
    uint32_t result;

    Locale_CountryIsShort = (len == 3);

    result = WIN32(EnumSystemLocalesA, (uint32_t)AT_Locale_CheckSecondaryCallback, 1u);

    if ((GAME_VAR(uint8_t, ADDR(Locale_MatchState)) & 4u) == 0) {
        Locale_MatchState = 0;
    }

    return result;
}
