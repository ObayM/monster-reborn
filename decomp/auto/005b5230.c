#include "../decomp.h"

/* returns whether side selected by bit 0 of [param+2] has fewer active slots than the other side */
GAME_FN(0x5b5230, CDECLCALL, uint32_t, CompareSideActiveSlots_5b5230, (uint8_t *param)) {
    uint32_t bit = param[2] & 1;
    uint32_t count1 = CALL(CountActiveSlots_569d50, 1 - bit);
    uint32_t count2 = CALL(CountActiveSlots_569d50, bit);
    return (int32_t)count1 < (int32_t)count2;
}
