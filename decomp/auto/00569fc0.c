#include "../decomp.h"

GAME_FN(0x569fc0, CDECLCALL, uint32_t, Zone_ShowBlocked, (void)) {
    uint32_t mask = 0;
    int32_t row = 0;
    int32_t bit = 0;
    do {
        int32_t col = 0;
        do {
            uint32_t r = CALL(Zone_IsUsable, row, col);
            mask |= (uint32_t)(r == 0) << (bit & 31);
            col++;
            bit++;
        } while (col < 5);
        row++;
    } while (bit < 10);
    return CALL(FieldView_ShowBlocked, mask);
}
