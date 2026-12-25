#include "../types/duel.h"

GAME_FN(0x5b4ec0, CDECLCALL, uint32_t, Cpu_WantsInfiniteCards, (Effect *effect, uint32_t cause)) {
    if (CALL(Cpu_HasNoCopyOut, effect, cause) != 0
        && PLAYER_OF(effect->player)->hand_count > 5)
        return 1;
    return 0;
}
