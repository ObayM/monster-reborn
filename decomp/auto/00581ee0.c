#include "../types/duel.h"

GAME_FN(0x581ee0, CDECLCALL, uint32_t, CanUse_Exchange, (Effect *effect, uint32_t unused, uint32_t value)) {
    if (PLAYER_OF(effect->player ^ 1)->hand_count == 0) return 0;
    uint32_t mine = PLAYER_OF(effect->player)->hand_count;
    return (int32_t)(mine - value) > 0;
}
