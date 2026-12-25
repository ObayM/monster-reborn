#include "../decomp.h"

/* builds the C runtime's ctype tables (flags at 0xa59841, case-map at 0xa59740) for the current code page */
GAME_FN(0x5c558a, CDECLCALL, void, CrtSetCtypeTables_5c558a, (void)) {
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

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da160), GAME_VAR(uint32_t, 0xa59714), (uint32_t)(uintptr_t)&cpinfo) == 1) {
        for (i = 0; i < 0x100; i++) buf[i] = (uint8_t)i;
        buf[0] = 0x20;
        {
            uint8_t first = cpinfo.LeadByte[0];
            if (first != 0) {
                uint8_t *p = &cpinfo.LeadByte[1];
                uint8_t al = first;
                do {
                    uint32_t lo_i = al;
                    uint32_t hi_i = *p;
                    if (lo_i <= hi_i) {
                        uint32_t j;
                        for (j = lo_i; j <= hi_i; j++) buf[j] = 0x20;
                    }
                    p += 2;
                    al = p[-1];
                } while (al != 0);
            }
        }
        CALL(GetStringTypeA_5cb181, 1, (uint32_t)(uintptr_t)buf, 0x100, (uint32_t)(uintptr_t)ctype,
                   GAME_VAR(uint32_t, 0xa59714), GAME_VAR(uint32_t, 0xa59944), 0);
        CALL(crtLCMapStringA_5c78e5, GAME_VAR(uint32_t, 0xa59944), 0x100, (uint32_t)(uintptr_t)buf, 0x100,
                   (uint32_t)(uintptr_t)up, 0x100, GAME_VAR(uint32_t, 0xa59714), 0);
        CALL(crtLCMapStringA_5c78e5, GAME_VAR(uint32_t, 0xa59944), 0x200, (uint32_t)(uintptr_t)buf, 0x100,
                   (uint32_t)(uintptr_t)lo, 0x100, GAME_VAR(uint32_t, 0xa59714), 0);
        for (i = 0; i < 0x100; i++) {
            if (ctype[i] & 1) {
                GAME_VAR(uint8_t, 0xa59841 + i) |= 0x10;
                GAME_VAR(uint8_t, 0xa59740 + i) = up[i];
            } else if (ctype[i] & 2) {
                GAME_VAR(uint8_t, 0xa59841 + i) |= 0x20;
                GAME_VAR(uint8_t, 0xa59740 + i) = lo[i];
            } else {
                GAME_VAR(uint8_t, 0xa59740 + i) = 0;
            }
        }
    } else {
        for (i = 0; i < 0x100; i++) {
            if (i >= 0x41 && i <= 0x5a) {
                GAME_VAR(uint8_t, 0xa59841 + i) |= 0x10;
                GAME_VAR(uint8_t, 0xa59740 + i) = (uint8_t)(i + 0x20);
            } else if (i >= 0x61 && i <= 0x7a) {
                GAME_VAR(uint8_t, 0xa59841 + i) |= 0x20;
                GAME_VAR(uint8_t, 0xa59740 + i) = (uint8_t)(i - 0x20);
            } else {
                GAME_VAR(uint8_t, 0xa59740 + i) = 0;
            }
        }
    }
}
