#include "../decomp.h"

/* scans a flag-selected table of 4-byte entries; returns 1 if any entry's masked 12-bit field yields a value < 0x15 from Bits_Get20 */
GAME_FN(0x580de0, CDECLCALL, uint32_t, sub_580de0, (uint8_t *param)) {
    uint32_t flag;
    uint32_t count;
    uint32_t i;

    flag = param[2] & 1;
    count = ((uint8_t *)0xa55d68)[flag * 3396];
    if (count == 0)
        return 0;
    i = 0;
    for (;;) {
        uint16_t w = *(uint16_t *)(0xa56434 + 4u * (i + 849u * flag));
        uint16_t r = (uint16_t)CALL_CDECL(0x4025d0, (uint32_t)(w & 0xfff));
        if (r < 0x15)
            return 1;
        i++;
        flag = param[2] & 1;
        count = ((uint8_t *)0xa55d68)[flag * 3396];
        if ((int32_t)i >= (int32_t)count)
            break;
    }
    return 0;
}
