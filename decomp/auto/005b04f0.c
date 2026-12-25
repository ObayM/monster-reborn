#include "../decomp.h"

GAME_FN(0x5b04f0, CDECLCALL, int32_t, Cpu_PickOpponentsHandCard, (uint32_t param_1)) {
    uint32_t r = CALL(Cpu_FindGoodCard, 0x1u - param_1);
    if (r == 0xffffffffu) {
        uint32_t idx = (0xffffffffu - param_1) & 1u;
        uint32_t n = *(uint8_t *)(ADDR(Player_HandCount) + idx * 0x0d44u);
        return (int32_t)CALL(Rand_Range, n);
    }
    return (int32_t)r;
}
