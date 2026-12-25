#include "../decomp.h"

/* CRT _setmbcp: set the multibyte code page and rebuild the lead-byte ctype table */
GAME_FN(0x5c5337, CDECLCALL, int32_t, Crt_SetMbCp, (uint32_t cp_in)) {
    struct { uint32_t maxlen; uint8_t def[2]; uint8_t lead[12]; uint8_t pad[2]; } info;
    uint32_t cp;
    int32_t ret = 0;
    uint8_t *tbl = (uint8_t *)ADDR(Codepage_CharFlags);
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
        uint32_t *p = (uint32_t *)0x5f0de8;
        uint32_t idx = 0;
        int found = 0;
        do {
            if (*p == cp) { found = 1; break; }
            p += 12;
            idx++;
        } while ((int32_t)(uintptr_t)p < 0x5f0ed8);

        if (found) {
            uint32_t k = 0;
            uint32_t off = idx * 0x30;
            uint8_t *rng = (uint8_t *)(0x5f0df8 + off);
            for (i = 0; i < 0x100; i++) tbl[i] = 0;
            tbl[0x100] = 0;
            do {
                uint8_t *q = rng;
                if (*rng != 0) {
                    uint8_t hi = q[1];
                    while (hi != 0) {
                        uint32_t c = q[0];
                        if (c <= hi) {
                            uint8_t bit = GAME_VAR(uint8_t, 0x5f0de0 + k);
                            do {
                                tbl[c + 1] |= bit;
                                c++;
                            } while (c <= hi);
                        }
                        q += 2;
                        if (*q == 0) break;
                        hi = q[1];
                    }
                }
                k++;
                rng += 8;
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
        for (i = 0; i < 0x100; i++) tbl[i] = 0;
        tbl[0x100] = 0;
        Codepage_Current = cp;
        if (info.maxlen <= 1) {
            Codepage_IsMultibyte = 0;
        } else {
            if (info.lead[0] != 0) {
                uint8_t *q = &info.lead[1];
                for (;;) {
                    uint8_t hi = *q;
                    uint32_t c;
                    if (hi == 0) break;
                    c = q[-1];
                    while (c <= hi) {
                        tbl[c + 1] |= 4;
                        c++;
                    }
                    q += 2;
                    if (q[-1] == 0) break;
                }
            }
            {
                uint32_t c = 1;
                do {
                    tbl[c + 1] |= 8;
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
