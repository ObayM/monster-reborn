#include "../decomp.h"

/* forwards two arguments to a method on a global object */
GAME_FN(0x4811f0, CDECLCALL, uint32_t, sub_4811f0, (uint32_t param_1, uint32_t param_2)) {
    return CALL(sub_481230, GAME_VAR(uint32_t, Phase_Buttons), param_1, param_2);
}
