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
        uint32_t *entry = (uint32_t *)0x5f0de8;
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
                            uint8_t bit = GAME_VAR(uint8_t, 0x5f0de0 + k);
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
            GAME_VAR(uint32_t, 0xa59720) = GAME_VAR(uint32_t, 0x5f0dec + off);
            GAME_VAR(uint32_t, 0xa59724) = GAME_VAR(uint32_t, 0x5f0df0 + off);
            GAME_VAR(uint32_t, 0xa59728) = GAME_VAR(uint32_t, 0x5f0df4 + off);
            CALL(Crt_SetCtypeTables);
            ret = 0;
            goto done;
        }
    }

    {
        /* not one of the known codepages: ask Windows for its lead-byte ranges */
        uint32_t ok = WIN32(GetCPInfo, cp, &info);
        if (ok != 1) {
            if (GAME_VAR(uint32_t, 0xa5391c) == 0) {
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
        GAME_VAR(uint32_t, 0xa59720) = 0;
        GAME_VAR(uint32_t, 0xa59724) = 0;
        GAME_VAR(uint32_t, 0xa59728) = 0;
        CALL(Crt_SetCtypeTables);
        ret = 0;
    }
done:
    CALL(Crt_Unlock, 0x19);
    return ret;
}
