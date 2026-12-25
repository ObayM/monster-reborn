#include "../types/duel.h"

GAME_FN(0x5b5920, CDECLCALL, int32_t, Cpu_WantsExchange, (Effect *effect)) {
    int32_t found = (int32_t)CALL(Cpu_FindGoodCard, effect->player ^ 1);
    return found >= 0;
}
