#include "../decomp.h"

/* true when the two combined counts reach at least 2 */
GAME_FN(0x581de0, CDECLCALL, uint32_t, SumTwoCountsGE2_581de0, (void)) {
    uint32_t a = CALL(Field_CountMonstersIf, 1, 1, 0);
    uint32_t b = CALL(Field_CountMonstersIf, 0, 1, 0);
    int32_t sum = (int32_t)(a + b);
    return (uint32_t)(sum >= 2);
}
