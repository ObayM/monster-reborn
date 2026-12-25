#include "../types/duel.h"

GAME_FN(0x582ea0, CDECLCALL, uint32_t, CanUse_FireSorcerer, (Effect *effect)) {
    return PLAYER_OF(effect->player)->hand_count >= 2;
}
