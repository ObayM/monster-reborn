#include "../decomp.h"

/* Checks a per-variant flag byte indexed by bit 0 of the byte at param+2; returns byte >= 2. */
GAME_FN(0x582EA0, CDECLCALL, uint32_t, sub_582ea0, (uint8_t *param_1)) {
    uint32_t a = *(uint8_t *)(param_1 + 2) & 1u;
    uint32_t ecx = a;

    ecx = ecx + ecx * 2u;
    ecx = ecx + ecx * 8u;
    ecx <<= 1;
    ecx -= a;
    ecx <<= 4;
    ecx += a;

    uint32_t value = *(uint8_t *)(Player_HandCount + ecx * 4u);
    return value >= 2u ? 1u : 0u;
}
