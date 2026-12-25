#include "../decomp.h"

/* forwards two arguments to a method on a global object */
GAME_FN(0x4811f0, CDECLCALL, uint32_t, PhaseButtons_ShowCurrent, (uint32_t param_1, uint32_t param_2)) {
    return CALL(PhaseButtons_Show, Phase_Buttons, param_1, param_2);
}
