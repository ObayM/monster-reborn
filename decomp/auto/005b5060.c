#include "../types/duel.h"

GAME_FN(0x5b5060, CDECLCALL, uint32_t, Cpu_WantsDarkHole, (Effect *effect)) {
    if (CALL(Cpu_WouldLoseNextTurn, effect->player) != 0)
        return 1;
    return (int32_t)CALL(Cpu_CompareFields, effect->player) < 0;
}
