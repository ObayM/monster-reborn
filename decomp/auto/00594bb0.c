#include "../decomp.h"

GAME_FN(0x594bb0, CDECLCALL, uint32_t, Ask_RemoveTrap, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t v = (GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
    uint32_t s = param_1[2] & 1;
    if ((v >> s) & 1) {
        return CALL(Cpu_AskTarget, param_1, param_2, 0x3ec);
    }
    return CALL(Ask_PickTarget, param_1, param_2);
}
