#include "../decomp.h"

GAME_FN(0x5b1ef0, CDECLCALL, uint32_t, Cpu_WantsGraverobbersRetribution, (uint8_t *param)) {
    uint32_t v = 1u - (uint32_t)(param[2] & 1u);
    return CALL(Banished_CountMonsters, v, 1u);
}
