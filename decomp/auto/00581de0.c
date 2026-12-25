#include "../decomp.h"

GAME_FN(0x581de0, CDECLCALL, uint32_t, CanUse_Riryoku, (void)) {
    uint32_t a = CALL(Field_CountMonstersIf, 1, 1, 0);
    uint32_t b = CALL(Field_CountMonstersIf, 0, 1, 0);
    int32_t sum = (int32_t)(a + b);
    return (uint32_t)(sum >= 2);
}
