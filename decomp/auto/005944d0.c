#include "../decomp.h"

/* Dispatches to one of two handlers based on a global config bit; returns the handler's full EDX:EAX result */
GAME_FN(0x5944d0, CDECLCALL, uint64_t, sub_5944d0, (uint8_t *param_1, uint32_t param_2)) {
    uint8_t config = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t selector = ((uint32_t)config >> 1) & 3;
    uint32_t index = param_1[2] & 1;

    if (((selector >> index) & 1) != 0) {
        return CALL64(Cpu_AskTarget, param_1, param_2, 500);
    }
    return CALL64(sub_593440, param_1, param_2);
}
