#include "../decomp.h"

GAME_FN(0x5b49a0, CDECLCALL, uint32_t, Cpu_WantsSpaceTyphoon, (uint8_t *param)) {
    uint32_t player = 1 - (*(uint8_t *)(param + 2) & 1);
    int32_t r = (int32_t)CALL(Field_CountSpells, player, 1, 0, 1);
    return r > 0;
}
