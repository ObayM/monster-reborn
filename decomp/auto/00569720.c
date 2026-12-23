#include "../decomp.h"

/* scans six card entries (slots 5..10) of one of two tables for an entry with ID != 0,
   flag bit 0x2 set at +0, and whose card ID matches the low 16 bits of param_2; returns slot or -1 */
GAME_FN(0x569720, CDECLCALL, int32_t, FindCardSlot_569720, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = param_1 & 1;
    uint8_t *p = (uint8_t *)(0x00a5604a + sel * 0xd44);
    int32_t i = 5;

    do {
        uint16_t id = *(uint16_t *)(p - 6) & 0xfff;
        if (id != 0 && (p[0] & 2) != 0) {
            uint16_t got = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)id);
            if (got == (uint16_t)param_2) {
                return i;
            }
        }
        i++;
        p += 0x90;
    } while (i <= 0xa);

    return -1;
}
