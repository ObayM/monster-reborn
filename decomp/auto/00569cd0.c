#include "../decomp.h"

/* counts the first 5 records in one of two tables whose id matches param2 and whose flag bit0 matches param3 */
GAME_FN(0x569cd0, CDECLCALL, int32_t, sub_569cd0, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    int32_t count = 0;
    uint8_t *rec = (uint8_t *)0xa55d74 + (param1 & 1) * 3396;
    int32_t n = 5;

    do {
        uint32_t f0 = *(uint32_t *)rec;
        if ((f0 & 0xfff) != 0) {
            uint16_t f6 = *(uint16_t *)(rec + 0x6);
            if ((f6 & 2) != 0 && (uint16_t)(f6 & 1) == (uint16_t)param3) {
                uint32_t id = CALL_CDECL(0x4022e0, f0 & 0xfff);
                if ((uint16_t)id == (uint16_t)param2) {
                    count = count + 1;
                }
            }
        }
        rec += 0x90;
        n = n - 1;
    } while (n != 0);

    return count;
}
