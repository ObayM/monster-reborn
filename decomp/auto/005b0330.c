#include "../decomp.h"

/* sums field 1 of the result of a per-slot query over slots 0..4; uses a different query when both args are equal */
GAME_FN(0x5b0330, CDECLCALL, int32_t, sub_5b0330, (uint32_t a, uint32_t b)) {
    uint32_t buf[3];
    int32_t sum = 0;
    int32_t i = 0;
    do {
        if (a == b) {
            CALL_CDECL(0x5add60, b, i, buf);
        } else {
            CALL_CDECL(0x5addc0, b, i, buf);
        }
        sum += (int32_t)buf[1];
        i++;
    } while (i < 5);
    return sum;
}
