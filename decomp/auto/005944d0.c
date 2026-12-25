#include "../decomp.h"

/* the computer tries the opponent's side first */
GAME_FN(0x5944d0, CDECLCALL, uint64_t, Ask_MonsterEitherSide, (uint8_t *param_1, uint32_t param_2)) {
    uint8_t config = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t selector = ((uint32_t)config >> 1) & 3;
    uint32_t index = param_1[2] & 1;

    if (((selector >> index) & 1) != 0) {
        return CALL64(Cpu_AskTarget, param_1, param_2, 500);
    }
    return CALL64(Ask_PickTarget, param_1, param_2);
}
