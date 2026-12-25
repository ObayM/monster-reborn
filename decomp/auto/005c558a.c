#include "../decomp.h"

/* builds the C runtime's ctype tables (flags at Codepage_LeadByteFlags, case-map at Codepage_CaseMap) for the current code page */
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

    if (WIN32(GetCPInfo, Codepage_Current, (uint32_t)(uintptr_t)&cpinfo) == 1) {
        for (i = 0; i < 0x100; i++) buf[i] = (uint8_t)i;
        buf[0] = 0x20;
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
                        for (j = start; j <= end; j++) buf[j] = 0x20;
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
            if (ctype[i] & 1) {
                GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + i) |= 0x10;
                GAME_VAR(uint8_t, ADDR(Codepage_CaseMap) + i) = up[i];
            } else if (ctype[i] & 2) {
                GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + i) |= 0x20;
                GAME_VAR(uint8_t, ADDR(Codepage_CaseMap) + i) = lo[i];
            } else {
                GAME_VAR(uint8_t, ADDR(Codepage_CaseMap) + i) = 0;
            }
        }
    } else {
        for (i = 0; i < 0x100; i++) {
            if (i >= 0x41 && i <= 0x5a) {
                GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + i) |= 0x10;
                GAME_VAR(uint8_t, ADDR(Codepage_CaseMap) + i) = (uint8_t)(i + 0x20);
            } else if (i >= 0x61 && i <= 0x7a) {
                GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + i) |= 0x20;
                GAME_VAR(uint8_t, ADDR(Codepage_CaseMap) + i) = (uint8_t)(i - 0x20);
            } else {
                GAME_VAR(uint8_t, ADDR(Codepage_CaseMap) + i) = 0;
            }
        }
    }
}
