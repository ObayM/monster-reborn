#include "../decomp.h"

GAME_FN(0x57dc10, CDECLCALL, uint32_t, Cost_MonsterReincarnation, (uint8_t *param_1)) {
    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x0e) != 0x0a) {
        CALL(Question_DiscardCost, (uint32_t)(param_1[2] & 1), 1, 1, 0);
    }
    return 1;
}
