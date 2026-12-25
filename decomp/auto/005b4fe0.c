#include "../decomp.h"

GAME_FN(0x5b4fe0, CDECLCALL, uint32_t, Cpu_WantsLastWill, (uint8_t *param)) {
    uint32_t sel = (uint32_t)*(uint8_t *)(param + 2) & 1u;
    uint32_t v = *(uint32_t *)(ADDR(Player_State) + sel * 0xd44u);
    return (v >> 24) & 1u;
}
