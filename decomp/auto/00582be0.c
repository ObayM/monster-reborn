#include "../decomp.h"

/* forwards a call with argument 0x14d to Terrain_Is */
GAME_FN(0x582be0, CDECLCALL, uint32_t, sub_582be0, (void)) {
    return CALL(Terrain_Is, 0x14d);
}
