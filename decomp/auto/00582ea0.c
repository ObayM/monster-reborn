#include "../decomp.h"

GAME_FN(0x582EA0, CDECLCALL, uint32_t, CanUse_FireSorcerer, (uint8_t *param_1)) {
    uint32_t a = *(uint8_t *)(param_1 + 2) & 1u;
    uint32_t ecx = a;

    ecx = ecx + ecx * 2u;
    ecx = ecx + ecx * 8u;
    ecx <<= 1;
    ecx -= a;
    ecx <<= 4;
    ecx += a;

    uint32_t value = *(uint8_t *)(ADDR(Player_HandCount) + ecx * 4u);
    return value >= 2u ? 1u : 0u;
}
