#include "../decomp.h"

GAME_FN(0x57f930, CDECLCALL, uint32_t, CanUse_FromHand, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    (void)param_1;
    (void)param_2;
    return param_3 != 0;
}
