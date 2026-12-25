#include "../decomp.h"

/* the computer takes a random one of the opponent's */
GAME_FN(0x594b70, CDECLCALL, uint32_t, Ask_AnyTarget, (uint32_t param_1, uint32_t param_2)) {
    uint8_t d = GAME_VAR(uint8_t, Duel_Seats);
    uint8_t dl = (uint8_t)((d >> 1) & 3);
    uint8_t cl = (uint8_t)(*(uint8_t *)(param_1 + 2) & 1);
    if (((dl >> cl) & 1) != 0) {
        return CALL(Cpu_AskTarget, param_1, param_2, 0);
    }
    return CALL(Ask_PickTarget, param_1, param_2);
}
