#include "../types/duel.h"

GAME_FN(0x5b48d0, CDECLCALL, uint32_t, Cpu_WantsLifeChange, (Effect *effect)) {
    return CALL(Cpu_CheckRapidFireMagician, effect->player);
}
