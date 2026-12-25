#include "../decomp.h"

GAME_FN(0x5a0dd0, CDECLCALL, uint32_t, Player_CanBattle, (uint32_t param_1)) {
    uint32_t off;
    if (GAME_VAR(uint16_t, Duel_Turn) == 0) {
        return 0;
    }
    off = (param_1 & 1) * 0xd44;
    if ((GAME_VAR(uint32_t, Player_State + off) & 0x40000) != 0) {
        return 0;
    }
    CALL(Player_UpdateAttackers, 0xa55d64, param_1, 0, 1);
    return GAME_VAR(uint16_t, Player_Attackers + off) != 0;
}
