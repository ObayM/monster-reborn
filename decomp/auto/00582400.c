#include "../decomp.h"

GAME_FN(0x582400, CDECLCALL, uint32_t, CanUse_ColdWave, (const uint8_t *param_1)) {
    uint32_t idx;

    if ((GAME_VAR(uint8_t, Duel_Phase) & 0xe) != 4) {
        return 0;
    }

    idx = param_1[2] & 1u;
    return ((~(*(uint32_t *)(Player_State + idx * 0xd44u))) >> 0x13) & 1u;
}
