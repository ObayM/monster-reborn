#include "../decomp.h"

GAME_FN(0x581600, CDECLCALL, uint32_t, CanUse_PainfulChoice, (uint8_t *param)) {
    uint32_t id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param);
    uint32_t sel = param[2] & 1;
    uint32_t r = CALL(Selection_Build, sel, id, 0);
    return (int32_t)r >= 5;
}
