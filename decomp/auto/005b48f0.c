#include "../types/duel.h"

GAME_FN(0x5b48f0, CDECLCALL, uint32_t, Cpu_WantsColdWave, (Effect *effect)) {
    return (int32_t)CALL(Cpu_CompareFields, effect->player) > 0;
}
