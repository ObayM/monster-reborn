#include "../decomp.h"

GAME_FN(0x5820a0, CDECLCALL, uint32_t, CanUse_CardDestruction, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t idx = param_1[2] & 1u;
    uint16_t entry = FIELD(uint16_t, (void *)ADDR(Player_HandCount), 3396u * idx);
    uint32_t diff = (uint32_t)(entry & 0xffu) - param_3;
    return ((int32_t)(entry >> 8) >= (int32_t)diff) ? 1u : 0u;
}
