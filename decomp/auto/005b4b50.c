#include "../types/duel.h"

GAME_FN(0x5b4b50, CDECLCALL, uint32_t, Cpu_WantsSoulRelease, (Effect *effect)) {
    uint8_t count = PLAYER_OF(effect->player ^ 1)->grave_count;
    return count >= 5;
}
