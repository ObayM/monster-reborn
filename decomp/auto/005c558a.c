#include "../decomp.h"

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
