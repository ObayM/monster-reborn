#include "../decomp.h"

GAME_FN(0x5751e0, CDECLCALL, uint32_t, Effect_SwitchPosition, (uint16_t *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    return CALL(Monster_SwitchPositionBy, param_2, param_3, param_4, param_5, (uint32_t)*param_1);
}
