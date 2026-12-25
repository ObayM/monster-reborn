#include "../decomp.h"

GAME_FN(0x57f570, CDECLCALL, uint32_t, CanUse_PayForDeckTop, (uint8_t *param)) {
    uint16_t w = *(uint16_t *)(param + 2);
    if ((w & 0x3000) != 0x2000)
        return 1;
    uint16_t v = *(uint16_t *)(ADDR(Player_LifePoints) + (uint32_t)(w & 1) * 0xd44u);
    return ((uint32_t)500 < (uint32_t)v) ? 2u : 0u;
}
