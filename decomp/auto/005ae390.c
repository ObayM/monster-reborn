#include "../decomp.h"

GAME_FN(0x5ae390, CDECLCALL, uint32_t, Cpu_CanAffordChainEnergy, (uint32_t side)) {
    int32_t lim = (int32_t)CALL(Field_CountActiveBoth, 0x436) * 500;
    uint32_t v = GAME_VAR(uint16_t, ADDR(Player_LifePoints) + (side & 1) * 3396);
    return (int32_t)v > lim;
}
