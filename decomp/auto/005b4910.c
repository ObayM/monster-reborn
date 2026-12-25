#include "../types/duel.h"

GAME_FN(0x5b4910, CDECLCALL, uint32_t, Cpu_WantsTremendousFire, (Effect *effect)) {
    uint32_t player = effect->player;
    return (int32_t)PLAYER_OF(player ^ 1)->life < (int32_t)PLAYER_OF(player)->life + 500;
}
