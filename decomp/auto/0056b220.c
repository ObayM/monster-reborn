#include "../types/duel.h"

/* Whether the terrain a field spell of this kind makes is the one in play */
GAME_FN(0x56b220, CDECLCALL, uint32_t, Terrain_Is, (uint32_t kind)) {
    uint16_t terrain = (uint16_t)CALL(Terrain_FromKind, kind);
    return DUEL.terrain == terrain;
}
