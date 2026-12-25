#include "../decomp.h"

/* scans a byte range with a character-class table; skips trail bytes of flagged lead bytes, returns -1 if a lead byte ends exactly at the end pointer */
GAME_FN(0x5c5dbb, CDECLCALL, uint32_t, Mbs_ValidateRange, (uint8_t *param_1, uint8_t *param_2)) {
    if (Codepage_IsMultibyte != 0) {
        uint32_t p = (uint32_t)param_1;
        uint32_t end = (uint32_t)param_2;
        CALL(Crt_Lock, 0x19);
        for (;;) {
            uint8_t c;
            if (p > end)
                break;
            c = *(uint8_t *)p;
            if (c == 0)
                break;
            if ((((const uint8_t *)&GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags)))[c] & 4) == 0) {
                p++;
                continue;
            }
            p++;
            if (p == end) {
                CALL(Crt_Unlock, 0x19);
                return 0xffffffffu;
            }
            if (*(uint8_t *)p == 0) {
                CALL(Crt_Unlock, 0x19);
                return 0;
            }
            p++;
        }
        CALL(Crt_Unlock, 0x19);
    }
    return 0;
}
