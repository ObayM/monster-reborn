#include "../types/duel.h"

GAME_FN(0x5b5b60, CDECLCALL, uint32_t, Cpu_WantsTimeWizard, (Effect *effect)) {
    return (int32_t)CALL(Cpu_CompareFields, effect->player) <= 0;
}
