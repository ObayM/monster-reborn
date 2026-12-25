#include "../decomp.h"

GAME_FN(0x582330, CDECLCALL, uint32_t, CanUse_MinorGoblinOfficial, (const uint8_t *param)) {
    uint32_t selector = param[2] & 1u;
    uint32_t index = (0xffffffffu - selector) & 1u;
    uint16_t value = *(const uint16_t *)(uintptr_t)(ADDR(Player_LifePoints) + index * 0xd44u);
    return (uint32_t)(value <= 0x0bb8u);
}
