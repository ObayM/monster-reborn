#include "../decomp.h"

/* forwards a 16-bit value and the remaining arguments to FUN_00575190 */
GAME_FN(0x5751e0, CDECLCALL, uint32_t, sub_5751e0, (uint16_t *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    return CALL(Monster_SwitchPositionBy, param_2, param_3, param_4, param_5, (uint32_t)*param_1);
}
