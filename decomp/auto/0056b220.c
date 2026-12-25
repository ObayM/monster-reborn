#include "../decomp.h"

GAME_FN(0x56b220, CDECLCALL, uint32_t, Terrain_Is, (uint32_t param_1)) {
    uint32_t r = CALL(Terrain_FromKind, param_1);
    uint16_t ax = (uint16_t)r;
    uint32_t cx = GAME_VAR(uint8_t, Duel_Terrain) & 0xf;
    return ((uint16_t)cx == ax) ? 1 : 0;
}
