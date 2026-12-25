#include "../decomp.h"

/* scans a byte range with a character-class table; skips trail bytes of flagged lead bytes, returns -1 if a lead byte ends exactly at the end pointer */
GAME_FN(0x5c5dbb, CDECLCALL, uint32_t, sub_5c5dbb, (uint8_t *param_1, uint8_t *param_2)) {
    if (GAME_VAR(uint32_t, 0xa5972c) != 0) {
        uint32_t p = (uint32_t)param_1;
        uint32_t end = (uint32_t)param_2;
        CALL(CrtLock_5c646e, 0x19);
        for (;;) {
            uint8_t c;
            if (p > end)
                break;
            c = *(uint8_t *)p;
            if (c == 0)
                break;
            if ((((const uint8_t *)&GAME_VAR(uint8_t, 0xa59841))[c] & 4) == 0) {
                p++;
                continue;
            }
            p++;
            if (p == end) {
                CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
                return 0xffffffffu;
            }
            if (*(uint8_t *)p == 0) {
                CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
                return 0;
            }
            p++;
        }
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
    }
    return 0;
}
