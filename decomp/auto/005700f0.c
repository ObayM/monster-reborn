#include "../decomp.h"

/* returns pointer to a per-player slot record, chosen by zone (param2) and index (param3) */
GAME_FN(0x5700f0, CDECLCALL, uint32_t, sub_5700f0_5700f0, (uint32_t player, uint32_t zone, int32_t idx)) {
    uint32_t p = player & 1;
    switch (zone) {
    case 0xb:
        return 0xa56434 + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xc:
        return 0xa566b4 + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xd:
        return 0xa56574 + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xe:
        return 0xa566f0 + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xf:
        return 0xa5686c + 4 * ((uint32_t)idx + 0x351 * p);
    }
    int32_t sum = (int32_t)(zone + (uint32_t)idx);
    if (sum <= 0xa) {
        return 0xa55d74 + (uint32_t)sum * 0x90 + 0x351 * p * 4;
    }
    uint32_t v = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
    if (player == (v & 1) && zone == ((v >> 8) & 7)) {
        return 0xa57864;
    }
    return 0xa578f4;
}
