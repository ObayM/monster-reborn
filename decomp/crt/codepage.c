/* Multibyte code page tables */
#include "../decomp.h"

/* CRT _setmbcp: set the multibyte code page and rebuild the lead-byte ctype table */
GAME_FN(0x5c5337, CDECLCALL, int32_t, Crt_SetMbCp, (uint32_t cp_in)) {
    struct { uint32_t max_size; uint8_t default_char[2]; uint8_t lead_byte[12]; uint8_t pad[2]; } info;
    uint32_t cp;
    int32_t ret = 0;
    uint8_t *charflags = (uint8_t *)ADDR(Codepage_CharFlags);
    int i;

    CALL(Crt_Lock, 0x19);
    cp = CALL(CRT_GetCodePage, cp_in);

    if (cp == Codepage_Current) {
        ret = 0;
        goto done;
    }
    if (cp == 0) {
        CALL(Crt_ClearMbTables);
        CALL(Crt_SetCtypeTables);
        ret = 0;
        goto done;
    }
    {
        /* the CRT's table of known codepages: five entries of twelve words, the id first,
         * then three values and four lead-byte range groups; one flag byte per group sits just before it */
        uint32_t *entry = (uint32_t *)ADDR(Crt_MbcpTable);
        uint32_t idx = 0;
        int found = 0;
        do {
            if (*entry == cp) { found = 1; break; }
            entry += 12;
            idx++;
        } while ((int32_t)(uintptr_t)entry < 0x5f0ed8);

        if (found) {
            uint32_t k = 0;
            uint32_t off = idx * 0x30;
            uint8_t *ranges = (uint8_t *)(0x5f0df8 + off);
            for (i = 0; i < 0x100; i++) charflags[i] = 0;
            charflags[0x100] = 0;
            do {
                uint8_t *pair = ranges;
                if (*ranges != 0) {
                    uint8_t hi = pair[1];
                    while (hi != 0) {
                        uint32_t c = pair[0];
                        if (c <= hi) {
                            uint8_t bit = GAME_VAR(uint8_t, ADDR(Crt_MbcpGroupFlags) + k);
                            do {
                                charflags[c + 1] |= bit;
                                c++;
                            } while (c <= hi);
                        }
                        pair += 2;
                        if (*pair == 0) break;
                        hi = pair[1];
                    }
                }
                k++;
                ranges += 8;
            } while (k < 4);
            Codepage_IsMultibyte = 1;
            Codepage_Current = cp;
            Codepage_Lcid = CALL(Crt_CodePageToLcid, cp);
            Codepage_MbTable1 = GAME_VAR(uint32_t, 0x5f0dec + off);
            Codepage_MbTable2 = GAME_VAR(uint32_t, 0x5f0df0 + off);
            Codepage_MbTable3 = GAME_VAR(uint32_t, 0x5f0df4 + off);
            CALL(Crt_SetCtypeTables);
            ret = 0;
            goto done;
        }
    }

    {
        /* not one of the known codepages: ask Windows for its lead-byte ranges */
        uint32_t ok = WIN32(GetCPInfo, cp, &info);
        if (ok != 1) {
            if (Crt_MbCodePage == 0) {
                ret = -1;
                goto done;
            }
            CALL(Crt_ClearMbTables);
            CALL(Crt_SetCtypeTables);
            ret = 0;
            goto done;
        }
        Codepage_Lcid = 0;
        for (i = 0; i < 0x100; i++) charflags[i] = 0;
        charflags[0x100] = 0;
        Codepage_Current = cp;
        if (info.max_size <= 1) {
            Codepage_IsMultibyte = 0;
        } else {
            if (info.lead_byte[0] != 0) {
                uint8_t *pair = &info.lead_byte[1];
                for (;;) {
                    uint8_t hi = *pair;
                    uint32_t c;
                    if (hi == 0) break;
                    c = pair[-1];
                    while (c <= hi) {
                        charflags[c + 1] |= 0x04;
                        c++;
                    }
                    pair += 2;
                    if (pair[-1] == 0) break;
                }
            }
            {
                uint32_t c = 1;
                do {
                    charflags[c + 1] |= 0x08;
                    c++;
                } while (c < 0xff);
            }
            Codepage_Lcid = CALL(Crt_CodePageToLcid, cp);
            Codepage_IsMultibyte = 1;
        }
        Codepage_MbTable1 = 0;
        Codepage_MbTable2 = 0;
        Codepage_MbTable3 = 0;
        CALL(Crt_SetCtypeTables);
        ret = 0;
    }
done:
    CALL(Crt_Unlock, 0x19);
    return ret;
}

/* CRT helper: resolves a code page selector (-2 OEM, -3 ANSI, -4 locale default) and sets the "user default" flag */
GAME_FN(0x5c54e4, CDECLCALL, int32_t, CRT_GetCodePage, (int32_t cp)) {
    uint32_t *isUserDefault = &Crt_MbCodePage;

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

/* maps a few key codes to their scan/character codes, 0 otherwise */
GAME_FN(0x5c552e, CDECLCALL, uint32_t, Crt_CodePageToLcid, (uint32_t code)) {
    switch (code) {
    case 0x3a4: return 0x411;
    case 0x3a8: return 0x804;
    case 0x3b5: return 0x412;
    case 0x3b6: return 0x404;
    default:    return 0;
    }
}

/* clears the 256-byte block at Codepage_CharFlags plus several related globals */
GAME_FN(0x5c5561, CDECLCALL, void, Crt_ClearMbTables, (void)) {
    uint32_t *flags = &GAME_VAR(uint32_t, ADDR(Codepage_CharFlags));

    for (uint32_t i = 0; i < 0x40; i++) flags[i] = 0;

    GAME_VAR(uint8_t, 0xa59940) = 0;
    Codepage_Current = 0;
    Codepage_IsMultibyte = 0;
    Codepage_Lcid = 0;
    Codepage_MbTable1 = 0;
    Codepage_MbTable2 = 0;
    Codepage_MbTable3 = 0;
}

#define CTYPE_UPPER 1
#define CTYPE_LOWER 2
#define CHAR_IS_UPPER 0x10
#define CHAR_IS_LOWER 0x20

/* builds the C runtime's ctype tables (flags at Codepage_LeadByteFlags,
    case-map at Codepage_CaseMap) for the current code page */
GAME_FN(0x5c558a, CDECLCALL, void, Crt_SetCtypeTables, (void)) {
    struct {
        uint32_t MaxCharSize;
        uint8_t DefaultChar[2];
        uint8_t LeadByte[12];
    } cpinfo;
    uint8_t buf[256];
    uint8_t up[256];
    uint8_t lo[256];
    uint16_t ctype[256];
    uint32_t i;
    uint8_t *char_flags = (uint8_t *)ADDR(Codepage_LeadByteFlags);
    uint8_t *case_map = (uint8_t *)ADDR(Codepage_CaseMap);

    if (WIN32(GetCPInfo, Codepage_Current, (uint32_t)(uintptr_t)&cpinfo) == 1) {
        for (i = 0; i < 0x100; i++) buf[i] = (uint8_t)i;
        buf[0] = ' ';
        /* the lead byte ranges come as (low, high) pairs, ending at a zero low byte */
        {
            uint8_t low = cpinfo.LeadByte[0];
            if (low != 0) {
                uint8_t *pair = &cpinfo.LeadByte[1];
                do {
                    uint32_t start = low;
                    uint32_t end = *pair;
                    if (start <= end) {
                        uint32_t j;
                        for (j = start; j <= end; j++) buf[j] = ' ';
                    }
                    pair += 2;
                    low = pair[-1];
                } while (low != 0);
            }
        }
        CALL(Crt_GetStringTypeA, 1, (uint32_t)(uintptr_t)buf, 0x100, (uint32_t)(uintptr_t)ctype,
                   Codepage_Current, Codepage_Lcid, 0);
        CALL(Crt_MapLocaleString, Codepage_Lcid, 0x100, (uint32_t)(uintptr_t)buf, 0x100,
                   (uint32_t)(uintptr_t)up, 0x100, Codepage_Current, 0);
        CALL(Crt_MapLocaleString, Codepage_Lcid, 0x200, (uint32_t)(uintptr_t)buf, 0x100,
                   (uint32_t)(uintptr_t)lo, 0x100, Codepage_Current, 0);
        for (i = 0; i < 0x100; i++) {
            if (ctype[i] & CTYPE_UPPER) {
                char_flags[i] |= CHAR_IS_UPPER;
                case_map[i] = up[i];
            } else if (ctype[i] & CTYPE_LOWER) {
                char_flags[i] |= CHAR_IS_LOWER;
                case_map[i] = lo[i];
            } else {
                case_map[i] = 0;
            }
        }
    } else {
        for (i = 0; i < 0x100; i++) {
            if (i >= 'A' && i <= 'Z') {
                char_flags[i] |= CHAR_IS_UPPER;
                case_map[i] = (uint8_t)(i + ('a' - 'A'));
            } else if (i >= 'a' && i <= 'z') {
                char_flags[i] |= CHAR_IS_LOWER;
                case_map[i] = (uint8_t)(i - ('a' - 'A'));
            } else {
                case_map[i] = 0;
            }
        }
    }
}

/* one-time initialization via Crt_SetMbCp */
GAME_FN(0x5c570f, CDECLCALL, void, Crt_InitMbCp, (void)) {
    if (Codepage_InitGuard == 0) {
        CALL(Crt_SetMbCp, 0xfffffffd);
        Codepage_InitGuard = 1;
    }
}
