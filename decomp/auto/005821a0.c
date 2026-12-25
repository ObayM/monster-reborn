#include "../decomp.h"

GAME_FN(0x5821a0, CDECLCALL, uint32_t, CanUse_Scapegoat, (uint8_t *param)) {
    uint32_t idx = param[2] & 1;

    if ((FIELD(uint32_t, (void *)ADDR(Player_State), idx * 0xd44u) & 0x10000u) != 0) {
        return 0;
    }

    if ((int32_t)CALL(Field_CountFreeZones, idx) < 4) {
        return 0;
    }

    return CALL(Player_CanSpecialSummon, param[2] & 1) != 0;
}
