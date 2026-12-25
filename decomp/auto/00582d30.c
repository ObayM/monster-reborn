#include "../types/duel.h"

GAME_FN(0x582d30, CDECLCALL, uint32_t, CanUse_CardOfSafeReturn, (Effect *effect)) {
    if (effect->part == 1) {
        uint32_t player = effect->player ^ effect->by_other;
        if (PLAYER_OF(player)->deck_count == 0)
            return 0;
    }
    return 1;
}
