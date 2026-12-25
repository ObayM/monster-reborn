#include "../decomp.h"

GAME_FN(0x5b4b50, CDECLCALL, uint32_t, Cpu_WantsSoulRelease, (uint32_t obj)) {
    uint32_t bit = FIELD(uint8_t, obj, 2) & 1u;
    uint32_t sel = (0xffffffffu - bit) & 1u;
    uint8_t v = FIELD(uint8_t, (uint8_t *)ADDR(Player_GraveCount), sel * 0xd44u);
    return (v >= 5u) ? 1u : 0u;
}
