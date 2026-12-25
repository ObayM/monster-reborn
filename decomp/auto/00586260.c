#include "../decomp.h"

GAME_FN(0x586260, CDECLCALL, uint32_t, Run_HirosShadowScout, (uint32_t param)) {
    uint32_t result = param;
    if ((FIELD(uint8_t, (uint8_t *)param, 0x4) & 0x4) == 0) {
        uint32_t sel = FIELD(uint8_t, (uint8_t *)param, 0x2) & 1u;
        result = CALL(Player_DrawCards, 1u - sel, 3, 1);
    }
    return result & 0xffff0000u;
}
