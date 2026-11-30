#include "../decomp.h"

/* builds a 10-bit mask of which (row, col) slots in a 2x5 grid return 0 from sub_569e10, then passes it to sub_4497b0 */
GAME_FN(0x569fc0, CDECLCALL, uint32_t, sub_569fc0, (void)) {
    uint32_t mask = 0;
    int32_t row = 0;
    int32_t bit = 0;
    do {
        int32_t col = 0;
        do {
            uint32_t r = CALL_CDECL(0x569e10, row, col);
            mask |= (uint32_t)(r == 0) << (bit & 31);
            col++;
            bit++;
        } while (col < 5);
        row++;
    } while (bit < 10);
    return CALL_CDECL(0x4497b0, mask);
}
