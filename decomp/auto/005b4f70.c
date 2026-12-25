#include "../types/duel.h"

GAME_FN(0x5b4f70, CDECLCALL, uint32_t, Cpu_WantsInsectBarrier, (Effect *effect, uint32_t cause)) {
    if (!CALL(Cpu_HasNoCopyOut, effect, cause))
        return 0;
    return (int32_t)CALL(Field_CountRace, 1 - effect->player, 0xa) > 0;
}
