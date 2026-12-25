#include "../decomp.h"

/* multibyte-aware strchr: searches string for a character or a two-byte multibyte character */
GAME_FN(0x5cfd6a, CDECLCALL, uint32_t, String_FindCharMb, (uint8_t *str, uint32_t ch)) {
    if (Codepage_IsMultibyte == 0) {
        return CALL(Crt_StrFindChar, str, ch);
    }

    CALL(Crt_Lock, 0x19);
    uint8_t *p = str;

    for (;;) {
        uint32_t c = *p;
        if (c == 0) {
            break;
        }
        if ((GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) == 0) {
            if (ch == c) {
                break;
            }
        } else {
            uint8_t next = p[1];
            p++;
            if (next == 0) {
                CALL(Crt_Unlock, 0x19);
                return 0;
            }
            if (ch == ((c << 8) | next)) {
                CALL(Crt_Unlock, 0x19);
                return (uint32_t)(p - 1);
            }
        }
        p++;
    }

    CALL(Crt_Unlock, 0x19);
    return (ch == (uint32_t)*p) ? (uint32_t)p : 0;
}
