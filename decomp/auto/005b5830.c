#include "../decomp.h"

/* queries the two ranges selected by bit 1 of the argument and tests whether the first range's upper bound falls inside the second */
GAME_FN(0x5b5830, CDECLCALL, uint32_t, sub_5b5830, (uint32_t arg))
{
    uint32_t a;
    int32_t slot0, slot4, slot8;
    int32_t x1, y1, m, x2, y2;
    uint32_t bit1, bit2;

    a = arg;
    bit1 = ((uint8_t *)&a)[2] & 1;
    CALL_CDECL(0x5aff10, 1u - bit1, &a, &slot0, 1);
    bit2 = ((uint8_t *)&a)[2] & 1;
    CALL_CDECL(0x5aff10, bit2, &slot4, &slot8, 1);

    x1 = (int32_t)a;
    y1 = slot0;
    m = (x1 > y1) ? x1 : y1;
    x2 = slot4;
    if (x2 > m) {
        return 0;
    }
    m = (x1 > y1) ? x1 : y1;
    y2 = slot8;
    return (y2 > m) ? 1u : 0u;
}
