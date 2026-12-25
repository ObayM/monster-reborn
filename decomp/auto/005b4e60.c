#include "../decomp.h"

GAME_FN(0x5b4e60, CDECLCALL, uint32_t, Cpu_WantsBurningLand, (uint8_t *param)) {
    uint32_t sel = param[2] & 1u;
    uint32_t other = (0xffffffffu - sel) & 1u;
    uint16_t *table = &GAME_VAR(uint16_t, Player_LifePoints);

    if (table[other * 0x6a2u] <= 0x1f4u) {
        return 1;
    }
    return table[sel * 0x6a2u] > 0x5dcu;
}
