#include "../decomp.h"

GAME_FN(0x5b4970, CDECLCALL, uint32_t, Cpu_WantsFeatherDuster, (const uint8_t *param)) {
    uint32_t player = 1 - (param[2] & 1);
    int32_t result = (int32_t)CALL(Field_CountSpells, player, 0, 0, 1);
    return (uint32_t)(result > 1);
}
