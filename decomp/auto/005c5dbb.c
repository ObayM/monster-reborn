#include "../decomp.h"

/* scans a byte range with the character-class table; skips trail bytes of lead bytes, -1 if a lead byte ends exactly at the end pointer */
GAME_FN(0x5c5dbb, CDECLCALL, uint32_t, Mbs_ValidateRange, (uint8_t *start, uint8_t *end)) {
    if (Codepage_IsMultibyte != 0) {
        uint8_t *p = start;
        CALL(Crt_Lock, 0x19);
        while (p <= end) {
            uint8_t c = *p;
            if (c == 0)
                break;
            if (!(Codepage_LeadByteFlags[c] & 4)) {
                p++;
                continue;
            }
            p++;
            if (p == end) {
                CALL(Crt_Unlock, 0x19);
                return 0xffffffffu;
            }
            if (*p == 0) {
                CALL(Crt_Unlock, 0x19);
                return 0;
            }
            p++;
        }
        CALL(Crt_Unlock, 0x19);
    }
    return 0;
}
