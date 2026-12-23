#include "../decomp.h"

/* counts the 5 slots of the selected bank (param1 & 1) that have flag 0x2 set and match param2 */
GAME_FN(0x569bf0, CDECLCALL, uint32_t, CountMatching_569bf0, (uint32_t param1, uint32_t param2)) {
    uint32_t count = 0;
    uint32_t i = 0;
    uint8_t *p = (uint8_t *)(0xa55d7a + (param1 & 1) * 0xd44);
    do {
        if ((*p & 2) != 0) {
            uint32_t r = CALL_CDECL(0x56f6d0, param1, i);
            if ((uint16_t)r == (uint16_t)param2) {
                count++;
            }
        }
        i++;
        p += 0x90;
    } while ((int32_t)i < 5);
    return count;
}
