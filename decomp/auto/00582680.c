#include "../decomp.h"

GAME_FN(0x582680, CDECLCALL, uint32_t, CanUse_TributeToSummon, (uint32_t param_1)) {
    if ((int32_t)CALL(Field_CountActiveBoth, 0x58a) > 0) {
        return 0;
    }
    {
        uint32_t v = *(uint8_t *)(param_1 + 2) & 1;
        return CALL(Player_CanSpecialSummon, v) != 0;
    }
}
