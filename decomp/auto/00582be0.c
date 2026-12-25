#include "../decomp.h"

GAME_FN(0x582be0, CDECLCALL, uint32_t, CanUse_TornadoWall, (void)) {
    return CALL(Terrain_Is, 0x14d);
}
