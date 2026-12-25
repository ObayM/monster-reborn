#include "../decomp.h"

GAME_FN(0x5674b0, CDECLCALL, uint32_t, Place_ForgetHistory, (uint32_t param_1, int32_t param_2)) {
    uint32_t index = param_1 & 1;
    uint32_t ecx = index * 0x351;
    uint32_t edx = (uint32_t)param_2 * 0x90;
    uint32_t addr = ADDR(Place_Card) + edx + ecx * 4;
    return CALL(Card_ForgetHistory, addr);
}
