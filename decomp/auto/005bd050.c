#include "../decomp.h"

GAME_FN(0x5bd050, CDECLCALL, uint32_t, Net_SendWords, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint16_t buf[3];
    buf[0] = (uint16_t)param_2;
    buf[1] = (uint16_t)param_3;
    buf[2] = (uint16_t)param_4;
    return CALL(Net_Send, param_1, (uint32_t)buf, 6,
                      ((uint32_t)(uint16_t)param_2 << 16) | (uint16_t)param_1);
}
