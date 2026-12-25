#include "../decomp.h"

GAME_FN(0x5b1320, CDECLCALL, uint32_t, Check_SetFlagBit2, (uint32_t p1, uint32_t p2)) {
    uint32_t r = CALL(Cpu_PickAttackTarget, p1, p2, 0, (uint16_t *)0xa579a6);
    uint16_t old = GAME_VAR(uint16_t, Cpu_Attack);
    uint16_t nv = (uint16_t)((old & 0xfffb) | ((r & 1) << 2));
    GAME_VAR(uint16_t, Cpu_Attack) = nv;
    return r & 1;
}
