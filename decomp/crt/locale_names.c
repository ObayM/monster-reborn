/* Matching locale names to Windows locales */
#include "../decomp.h"

/* the CRT's LC_STRINGS, three names one after another */
typedef struct {
    char language[0x40], country[0x40], codepage[0x40];
} LocaleStrings;

/* CRT __get_qualified_locale: resolves locale and codepage from a LC_ID-like struct */
GAME_FN(0x5c92a0, CDECLCALL, uint32_t, Locale_GetQualified, (char *id, uint16_t *outId, char *outName)) {
    uint32_t codePage;
    char *country;

    if (Locale_GetInfoProc == 0) {
        if (CALL(System_IsWinNT) != 0) {
            Locale_GetInfoProc = IMPORT(GetLocaleInfoA);
        } else {
            Locale_GetInfoProc = AT_Locale_GetTableString;
        }
    }
    if (id != NULL) {
        GAME_VAR(char *, ADDR(Locale_WantedLanguage)) = id;
        if (*id != 0) {
            CALL(Locale_SearchStringTable, 0x5f18e0, 0x40, &Locale_WantedLanguage);
        }
        country = ((LocaleStrings *)id)->country;
        GAME_VAR(char *, ADDR(Locale_WantedCountry)) = country;
        if (country != NULL && *country != 0) {
            CALL(Locale_SearchStringTable, 0x5f1828, 0x16, &Locale_WantedCountry);
            country = GAME_VAR(char *, ADDR(Locale_WantedCountry));
        }
        Locale_MatchState = 0;
        {
            char *language = GAME_VAR(char *, ADDR(Locale_WantedLanguage));
            if (language != NULL && *language != 0) {
                if (country != NULL && *country != 0) {
                    CALL(Locale_InitGlobals);
                } else {
                    CALL(Locale_InitPrimary);
                }
                goto done;
            }
            if (country != NULL && *country != 0) {
                CALL(Locale_InitSecondary);
                goto done;
            }
        }
    }
    CALL(Locale_SetUserDefault);
done:
    if (Locale_MatchState == 0)
        return 0;
    codePage = CALL(Locale_GetCodePage, ((LocaleStrings *)id)->codepage);
    if (codePage == 0)
        return 0;
    if (WIN32(IsValidCodePage, codePage & 0xffff) == 0)
        return 0;
    if (WIN32(IsValidLocale, Locale_PrimaryMatchId, 1) == 0)
        return 0;
    if (outId != NULL) {
        outId[0] = GAME_VAR(uint16_t, ADDR(Locale_PrimaryMatchId));
        outId[1] = GAME_VAR(uint16_t, ADDR(Locale_MatchedLocaleId));
        outId[2] = (uint16_t)codePage;
    }
    if (outName != NULL) {
        if (CALL_STD(Locale_GetInfoProc, Locale_PrimaryMatchId, 0x1001, outName, 0x40) == 0)
            return 0;
        if (CALL_STD(Locale_GetInfoProc, Locale_MatchedLocaleId, 0x1002, ((LocaleStrings *)outName)->country,
            0x40) == 0)
            return 0;
        CALL(Crt_IntToString, codePage, ((LocaleStrings *)outName)->codepage, 10);
    }
    return 1;
}

/* binary search over 8-byte table entries {key, value}; on a match *match is replaced by a pointer to the value */
GAME_FN(0x5c941d, CDECLCALL, void, Locale_SearchStringTable, (int32_t table, int32_t high, int32_t *match)) {
    int32_t low = 0;
    int32_t cmp = 1;
    if (high < 0) return;
    for (;;) {
        int32_t middle;
        if (cmp == 0) return;
        middle = (high + low) / 2;
        cmp = (int32_t)CALL(Crt_StrCompareNoCase, *match, FIELD(uint32_t, table, middle * 8));
        if (cmp == 0) {
            *match = table + middle * 8 + 4;
        } else if (cmp < 0) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
        if (!(low <= high)) return;
    }
}

/* fills the locale globals from the wanted language and country, then keeps the flag set only
 * if the locale enumerator matched everything */
GAME_FN(0x5c9475, CDECLCALL, void, Locale_InitGlobals, (void)) {
    uint32_t len = CALL(Crt_StrLen, Locale_WantedLanguage);
    Locale_LanguageIsShort = (len == 3);

    len = CALL(Crt_StrLen, Locale_WantedCountry);
    Locale_PrimaryMatchId = 0;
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

/* EnumSystemLocales callback: matches a locale's country and language with the wanted ones. */
GAME_FN(0x5c94fc, STDCALL, uint32_t, Locale_CheckLocale, (uint32_t locale_text)) {
    uint8_t name[0x78];
    uint32_t locale_id;
    uint32_t info_type;
    uint32_t got;
    uint32_t prefix_length;

    locale_id = CALL(String_HexToInt, locale_text);

    info_type = (((0u - (uint32_t)(Locale_CountryIsShort != 0)) & 0xfffff005) + 0x1002);
    got = CALL_STD(Locale_GetInfoProc, locale_id, info_type, (uint32_t)name, 0x78);
    if (got == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedCountry, (uint32_t)name) == 0) {
        info_type = (((0u - (uint32_t)(Locale_LanguageIsShort != 0)) & 0xfffff002) + 0x1001);
        got = CALL_STD(Locale_GetInfoProc, locale_id, info_type, (uint32_t)name, 0x78);
        if (got == 0) {
            Locale_MatchState = 0;
            return 1;
        }
        if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, (uint32_t)name) == 0) {
            Locale_MatchState |= 0x304;
            Locale_MatchedLocaleId = locale_id;
            Locale_PrimaryMatchId = locale_id;
        } else if ((Locale_MatchState & 2) == 0) {
            prefix_length = Locale_PrimaryLength;
            if (prefix_length == 0 ||
                CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, (uint32_t)name, prefix_length) != 0) {
                if ((Locale_MatchState & 1) == 0) {
                    if (CALL(Locale_IsNotInLangTable, locale_id) != 0) {
                        Locale_MatchState |= 1;
                        Locale_MatchedLocaleId = locale_id;
                    }
                }
            } else {
                Locale_MatchState |= 2;
                Locale_MatchedLocaleId = locale_id;
                if (CALL(Crt_StrLen, Locale_WantedLanguage) == Locale_PrimaryLength) {
                    Locale_PrimaryMatchId = locale_id;
                }
            }
        }
    }

    if ((Locale_MatchState & 0x300) == 0x300) {
        goto done;
    }

    info_type = (((0u - (uint32_t)(Locale_LanguageIsShort != 0)) & 0xfffff002) + 0x1001);
    got = CALL_STD(Locale_GetInfoProc, locale_id, info_type, (uint32_t)name, 0x78);
    if (got == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, (uint32_t)name) == 0) {
        Locale_MatchState |= 0x200;
        if (Locale_LanguageIsShort != 0) {
            goto country_found;
        }
        if (Locale_PrimaryLength == 0) {
            goto country_found;
        }
        if (CALL(Crt_StrLen, Locale_WantedLanguage) != Locale_PrimaryLength) {
            goto country_found;
        }
        if (CALL(Locale_CheckCodePage, locale_id, 1) == 0) {
            goto done;
        }
    } else {
        if (Locale_LanguageIsShort != 0) {
            goto done;
        }
        if (Locale_PrimaryLength == 0) {
            goto done;
        }
        if (CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, (uint32_t)name, Locale_PrimaryLength) != 0) {
            goto done;
        }
        if (CALL(Locale_CheckCodePage, locale_id, 0) == 0) {
            goto done;
        }
    }

country_found:
    Locale_MatchState |= 0x100;
    if (Locale_PrimaryMatchId == 0) {
        Locale_PrimaryMatchId = locale_id;
    }

done:
    return ((~Locale_MatchState) >> 2) & 1;
}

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

/* callback for EnumSystemLocales: accepts the locale when its language matches the wanted one */
GAME_FN(0x5c9756, STDCALL, uint32_t, Locale_CheckPrimaryCallback, (uint32_t locale_name)) {
    uint8_t buf[0x78];
    uint32_t locale_id = CALL(String_HexToInt, locale_name);
    uint32_t code = (Locale_LanguageIsShort != 0) ? 3u : 0x1001u;
    uint32_t r = CALL_STD(Locale_GetInfoProc, locale_id, code, buf, 0x78);
    if (r == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, buf) == 0) {
        if (Locale_LanguageIsShort == 0 && CALL(Locale_CheckCodePage, locale_id, 1) == 0)
            return (~Locale_MatchState >> 2) & 1;
    } else if (Locale_LanguageIsShort != 0 ||
               Locale_PrimaryLength == 0 ||
               CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, buf, Locale_PrimaryLength) != 0 ||
               CALL(Locale_CheckCodePage, locale_id, 0) == 0) {
        return (~Locale_MatchState >> 2) & 1;
    }

    Locale_MatchState |= 4;
    Locale_MatchedLocaleId = locale_id;
    Locale_PrimaryMatchId = locale_id;
    return (~Locale_MatchState >> 2) & 1;
}

/* determines whether a locale string has length 3, enumerates system locales, and clears a flag */
GAME_FN(0x5c9813, CDECLCALL, uint32_t, Locale_InitSecondary, (void)) {
    Locale_CountryIsShort = (CALL(Crt_StrLen, Locale_WantedCountry) == 3);

    uint32_t result = WIN32(EnumSystemLocalesA, (uint32_t)AT_Locale_CheckSecondaryCallback, 1);

    if ((Locale_MatchState & 4) == 0) {
        Locale_MatchState = 0;
    }

    return result;
}

/* enumeration callback: looks the locale up, compares its name, and flags a match in Locale_MatchState and the two id globals */
GAME_FN(0x5c984a, STDCALL, uint32_t, Locale_CheckSecondaryCallback, (const char *s)) {
    uint32_t id = (uint32_t)CALL(String_HexToInt, s);
    uint32_t type = Locale_CountryIsShort ? 7 : 0x1002;
    uint8_t buf[0x78];

    if (CALL_STD(Locale_GetInfoProc, id, type, buf, 0x78) == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedCountry, buf) == 0 && CALL(Locale_IsNotInLangTable, id) != 0) {
        Locale_MatchState |= 4;
        Locale_MatchedLocaleId = id;
        Locale_PrimaryMatchId = id;
    }

    return (Locale_MatchState & 4) == 0;
}

/* sets locale flags, reads the user's default LCID and caches it in two globals */
GAME_FN(0x5c98d0, CDECLCALL, void, Locale_SetUserDefault, (void)) {
    GAME_VAR(uint16_t, ADDR(Locale_MatchState)) |= 0x104;

    uint32_t lcid = WIN32(GetUserDefaultLCID);
    Locale_MatchedLocaleId = lcid;
    Locale_PrimaryMatchId = lcid;
}

/* turns a code page string ("ACP"/"OCP"/explicit) into a number, asking the system for "ACP" and "OCP" */
GAME_FN(0x5c98ea, CDECLCALL, uint32_t, Locale_GetCodePage, (char *s)) {
    uint8_t buf[8];
    uint32_t type;

    if (s == NULL || *s == '\0' || CALL(Crt_StrCmp, s, STR(0x5de568, "ACP")) == 0) {
        type = 0x1004;
    } else if (CALL(Crt_StrCmp, s, STR(0x5de564, "OCP")) != 0) {
        return CALL(Atoi_Parse, s);
    } else {
        type = 0xb;
    }

    if (CALL_STD(Locale_GetInfoProc, Locale_MatchedLocaleId, type, buf, 8) == 0) {
        return 0;
    }
    return CALL(Atoi_Parse, buf);
}

/* scans a 10-entry table of language codes; returns 0 if the value is present, 1 otherwise */
GAME_FN(0x5c9950, CDECLCALL, uint32_t, Locale_IsNotInLangTable, (uint16_t value)) {
    for (const uint16_t *entry = (const uint16_t *)ADDR(Locale_LangIds); (uint32_t)entry < ADDR(Locale_CountryTable); entry++) {
        if (value == *entry) {
            return 0;
        }
    }
    return 1;
}

/* checks a locale's language name against the requested language; returns 0 if the lookup fails or the name does not match */
GAME_FN(0x5c996f, CDECLCALL, uint32_t, Locale_CheckCodePage, (int32_t langId, int32_t flag)) {
    uint8_t buf[0x78];
    uint32_t found = CALL_STD(Locale_GetInfoProc, (uint32_t)((langId & 0x3ff) | 0x400), 1, buf, 0x78);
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

/* returns 1 if running on a Windows NT-family OS (platform id == VER_PLATFORM_WIN32_NT) */
GAME_FN(0x5c99d1, CDECLCALL, uint32_t, System_IsWinNT, (void)) {
    uint32_t info[0x94 / 4];
    info[0] = 0x94;

    if (WIN32(GetVersionExA, info) != 0 && info[4] == 2) {
        return 1;
    }
    return 0;
}

/* Binary-searches the built-in locale table (keyed by LCID) for a string for the given LCTYPE;
   if none (or bad size), falls back to GetLocaleInfoA. */
GAME_FN(0x5c9a07, STDCALL, int, Locale_GetTableString,
        (uint32_t lcid, uint32_t lctype, char *buf, int cch))
{
    int lo = 0;
    int hi = 0x1a;
    const uint8_t *table = (const uint8_t *)ADDR(Locale_StringTable);

    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        const uint8_t *entry = table + mid * 0x2c;
        uint32_t key = *(const uint32_t *)entry;

        if (lcid == key) {
            const char *src;
            switch (lctype) {
            case 1:      src = (const char *)(entry + 0x04); break;
            case 3:      src = (const char *)(entry + 0x10); break;
            case 7:      src = (const char *)(entry + 0x18); break;
            case 0xb:    src = (const char *)(entry + 0x1c); break;
            case 0x1001: src = *(const char *const *)(entry + 0x0c); break;
            case 0x1002: src = *(const char *const *)(entry + 0x14); break;
            case 0x1004: src = (const char *)(entry + 0x24); break;
            default:     src = NULL; break;
            }

            if (src && cch >= 1) {
                CALL(Crt_StrNCopy, buf, src, (uint32_t)(cch - 1));
                buf[cch - 1] = '\0';
                return 1;
            }
            return (int)WIN32(GetLocaleInfoA, lcid, lctype, buf, (uint32_t)cch);
        }

        if (lcid < key)
            hi = mid - 1;
        else
            lo = mid + 1;
    }

    return (int)WIN32(GetLocaleInfoA, lcid, lctype, buf, (uint32_t)cch);
}

/* counts leading ASCII letters in a string */
GAME_FN(0x5c9b26, CDECLCALL, int32_t, String_CountLeadingAlpha, (const char *s)) {
    int32_t n = 0;
    for (;;) {
        char c = *s++;
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            return n;
        n++;
    }
}
