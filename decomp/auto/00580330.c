#include "../decomp.h"

GAME_FN(0x580330, CDECLCALL, uint32_t, CanUse_ToonWorld, (const uint8_t *param)) {
    uint32_t bit = *(const uint8_t *)(param + 2) & 1u;
    uint16_t value = (&GAME_VAR(uint16_t, Player_LifePoints))[bit * 1698u];
    return (uint32_t)value > 0x3e8u;
}
