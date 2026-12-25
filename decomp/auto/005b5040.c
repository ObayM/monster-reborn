#include "../types/duel.h"

GAME_FN(0x5b5040, CDECLCALL, uint32_t, Cpu_WantsFusionGate, (Effect *effect, uint32_t cause)) {
    if (effect->part != 0)
        return 1;
    return CALL(Cpu_WantsTerrain, effect, cause);
}
