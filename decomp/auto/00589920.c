#include "../decomp.h"

GAME_FN(0x589920, CDECLCALL, uint16_t, Run_UpstartGoblin, (uint8_t *param)) {
    if ((FIELD(uint8_t, param, 4) & 4) != 0) {
        return 0;
    }
    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80) {
        return 0;
    }
    uint32_t bit = FIELD(uint8_t, param, 2) & 1;
    CALL(Player_Draw, bit, 1u);
    uint32_t bit2 = FIELD(uint8_t, param, 2) & 1;
    CALL(Player_GainLife, 1u - bit2, 1000u);
    return 0x7fu;
}
