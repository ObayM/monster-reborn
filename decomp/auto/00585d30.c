#include "../decomp.h"

GAME_FN(0x585d30, CDECLCALL, uint32_t, Run_ChainsawInsect, (uint8_t *param_1)) {
    uint32_t arg1 = 1 - (*(uint8_t *)(param_1 + 2) & 1);
    return CALL(Player_Draw, arg1, 2) & 0xffff0000u;
}
