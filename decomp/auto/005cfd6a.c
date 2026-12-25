#include "../decomp.h"

/* multibyte-aware strchr: searches string for a character or a two-byte multibyte character */
GAME_FN(0x5cfd6a, CDECLCALL, uint32_t, StrChrMb_5cfd6a, (uint8_t *str, uint32_t ch)) {
    if (GAME_VAR(uint32_t, 0xa5972c) == 0) {
        return CALL(strchr_5cfe40, str, ch);
    }

    CALL(CrtLock_5c646e, 0x19);
    uint8_t *p = str;

    for (;;) {
        uint32_t c = *p;
        if (c == 0) {
            break;
        }
        if ((GAME_VAR(uint8_t, 0xa59841 + c) & 4) == 0) {
            if (ch == c) {
                break;
            }
        } else {
            uint8_t next = p[1];
            p++;
            if (next == 0) {
                CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
                return 0;
            }
            if (ch == ((c << 8) | next)) {
                CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
                return (uint32_t)(p - 1);
            }
        }
        p++;
    }

    CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
    return (ch == (uint32_t)*p) ? (uint32_t)p : 0;
}
