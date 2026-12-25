#include "../decomp.h"

GAME_FN(0x57f2c0, CDECLCALL, uint32_t, CanUse_Kuriboh, (uint32_t param)) {
    uint8_t dl = GAME_VAR(uint8_t, Duel_Phase);
    uint16_t w = *(uint16_t *)(param + 2);
    if ((((uint8_t)w ^ dl) & 1) == 0)
        return 0;
    return ((uint32_t)w & 0xfc0u) == 0x340u ? 1u : 0u;
}
