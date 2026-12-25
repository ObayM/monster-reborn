#include "../decomp.h"

/* queries a device ID/string through a callback and compares it against configured values, updating status flags */
GAME_FN(0x5c94fc, STDCALL, uint32_t, Locale_CheckLocale, (uint32_t arg)) {
    uint8_t buf[0x78];
    uint32_t id;
    uint32_t code;
    uint32_t r;
    uint32_t limit;

    id = CALL(String_HexToInt, arg);

    code = (((0u - (uint32_t)(Locale_CountryIsShort != 0)) & 0xfffff005u) + 0x1002u);
    r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, code, (uint32_t)buf, 0x78u);
    if (r == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedCountry, (uint32_t)buf) == 0) {
        code = (((0u - (uint32_t)(Locale_LanguageIsShort != 0)) & 0xfffff002u) + 0x1001u);
        r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, code, (uint32_t)buf, 0x78u);
        if (r == 0) {
            Locale_MatchState = 0;
            return 1;
        }
        if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, (uint32_t)buf) == 0) {
            Locale_MatchState |= 0x304u;
            GAME_VAR(uint32_t, 0xa53a54) = id;
            GAME_VAR(uint32_t, 0xa53a38) = id;
        } else if ((Locale_MatchState & 2u) == 0) {
            limit = Locale_PrimaryLength;
            if (limit == 0 ||
                CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, (uint32_t)buf, limit) != 0) {
                if ((Locale_MatchState & 1u) == 0) {
                    if (CALL(Locale_IsNotInLangTable, id) != 0) {
                        Locale_MatchState |= 1u;
                        GAME_VAR(uint32_t, 0xa53a54) = id;
                    }
                }
            } else {
                Locale_MatchState |= 2u;
                GAME_VAR(uint32_t, 0xa53a54) = id;
                if (CALL(Crt_StrLen, Locale_WantedLanguage) == Locale_PrimaryLength)
                    GAME_VAR(uint32_t, 0xa53a38) = id;
            }
        }
    }

    if ((Locale_MatchState & 0x300u) == 0x300u)
        goto done;

    code = (((0u - (uint32_t)(Locale_LanguageIsShort != 0)) & 0xfffff002u) + 0x1001u);
    r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, code, (uint32_t)buf, 0x78u);
    if (r == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, (uint32_t)buf) == 0) {
        Locale_MatchState |= 0x200u;
        if (Locale_LanguageIsShort != 0) goto set100;
        if (Locale_PrimaryLength == 0) goto set100;
        if (CALL(Crt_StrLen, Locale_WantedLanguage) != Locale_PrimaryLength) goto set100;
        if (CALL(Locale_CheckCodePage, id, 1) == 0) goto done;
    } else {
        if (Locale_LanguageIsShort != 0) goto done;
        if (Locale_PrimaryLength == 0) goto done;
        if (CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, (uint32_t)buf, Locale_PrimaryLength) != 0) goto done;
        if (CALL(Locale_CheckCodePage, id, 0) == 0) goto done;
    }

set100:
    Locale_MatchState |= 0x100u;
    if (GAME_VAR(uint32_t, 0xa53a38) == 0)
        GAME_VAR(uint32_t, 0xa53a38) = id;

done:
    return ((~Locale_MatchState) >> 2) & 1u;
}
