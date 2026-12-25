#include "../decomp.h"

GAME_FN(0x57f940, CDECLCALL, uint32_t, CanUse_NeedleBall, (const uint8_t *param)) {
    uint32_t bit = *(const uint8_t *)(param + 2) & 1u;
    uint16_t value = (&GAME_VAR(uint16_t, Player_LifePoints))[bit * 1698u];
    return (uint32_t)value > 2000u;
}
