#include "../types/duel.h"

GAME_FN(0x5b5010, CDECLCALL, uint32_t, Cpu_WantsTerrain, (Effect *effect)) {
    return PLACE_OF(effect->player, PLACE_FIELD)->card.id == 0;
}
