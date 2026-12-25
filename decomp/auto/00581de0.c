#include "../decomp.h"

GAME_FN(0x581de0, CDECLCALL, uint32_t, CanUse_Riryoku, (void)) {
    int32_t count = (int32_t)(CALL(Field_CountMonstersIf, 1, 1, 0) + CALL(Field_CountMonstersIf, 0, 1, 0));
    return count >= 2;
}
