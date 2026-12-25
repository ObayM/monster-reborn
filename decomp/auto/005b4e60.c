#include "../types/duel.h"

/* wants it when the other player is low on life points, or we have plenty to spare */
GAME_FN(0x5b4e60, CDECLCALL, uint32_t, Cpu_WantsBurningLand, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(1 - player)->life <= 500) {
        return 1;
    }
    return PLAYER_OF(player)->life > 1500;
}
